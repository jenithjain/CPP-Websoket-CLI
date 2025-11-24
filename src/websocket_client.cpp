#include "websocket_client.h"
#include <iostream>

namespace websocket {

WebSocketClient::WebSocketClient()
    : ssl_context_(ssl::context::tlsv12_client),
      status_(ConnectionStatus::DISCONNECTED),
      use_ssl_(false),
      running_(false) {
  // Set SSL options for secure connections
  ssl_context_.set_default_verify_paths();
  ssl_context_.set_verify_mode(ssl::verify_none);  // For testing; use verify_peer in production
}

WebSocketClient::~WebSocketClient() {
  Stop();
  Disconnect();
}

bool WebSocketClient::Connect(const std::string& host,
                               const std::string& port,
                               const std::string& path,
                               bool use_ssl) {
  std::lock_guard<std::mutex> lock(mutex_);
  
  if (status_ == ConnectionStatus::CONNECTED) {
    return true;
  }

  try {
    UpdateStatus(ConnectionStatus::CONNECTING, "Connecting to server...");
    
    host_ = host;
    use_ssl_ = use_ssl;
    
    resolver_ = std::make_unique<tcp::resolver>(io_context_);
    auto const results = resolver_->resolve(host, port);

    if (use_ssl_) {
      // Create SSL WebSocket stream
      wss_stream_ = std::make_unique<websocket::stream<beast::ssl_stream<tcp::socket>>>(
          io_context_, ssl_context_);

      // Set SNI Hostname (many hosts need this to handshake successfully)
      if (!SSL_set_tlsext_host_name(wss_stream_->next_layer().native_handle(), host.c_str())) {
        throw beast::system_error(
            beast::error_code(static_cast<int>(::ERR_get_error()),
                              net::error::get_ssl_category()),
            "Failed to set SNI Hostname");
      }

      // Connect to the server
      auto ep = net::connect(
          beast::get_lowest_layer(*wss_stream_), results);

      // Perform SSL handshake
      wss_stream_->next_layer().handshake(ssl::stream_base::client);

      // Set WebSocket decorators
      wss_stream_->set_option(
          websocket::stream_base::decorator([](websocket::request_type& req) {
            req.set(http::field::user_agent,
                    std::string(BOOST_BEAST_VERSION_STRING) +
                        " websocket-client");
          }));

      // Perform WebSocket handshake
      wss_stream_->handshake(host + ':' + std::to_string(ep.port()), path);

    } else {
      // Create non-SSL WebSocket stream
      ws_stream_ = std::make_unique<websocket::stream<tcp::socket>>(io_context_);

      // Connect to the server
      auto ep = net::connect(
          beast::get_lowest_layer(*ws_stream_), results);

      // Set WebSocket decorators
      ws_stream_->set_option(
          websocket::stream_base::decorator([](websocket::request_type& req) {
            req.set(http::field::user_agent,
                    std::string(BOOST_BEAST_VERSION_STRING) +
                        " websocket-client");
          }));

      // Perform WebSocket handshake
      ws_stream_->handshake(host + ':' + std::to_string(ep.port()), path);
    }

    UpdateStatus(ConnectionStatus::CONNECTED, "Connected successfully");
    return true;

  } catch (const std::exception& e) {
    UpdateStatus(ConnectionStatus::ERROR, std::string("Connection failed: ") + e.what());
    return false;
  }
}

bool WebSocketClient::SendText(const std::string& message) {
  std::lock_guard<std::mutex> lock(mutex_);
  
  if (status_ != ConnectionStatus::CONNECTED) {
    return false;
  }

  try {
    if (use_ssl_) {
      wss_stream_->text(true);
      wss_stream_->write(net::buffer(message));
    } else {
      ws_stream_->text(true);
      ws_stream_->write(net::buffer(message));
    }
    return true;
  } catch (const std::exception& e) {
    UpdateStatus(ConnectionStatus::ERROR, std::string("Send failed: ") + e.what());
    return false;
  }
}

bool WebSocketClient::SendBinary(const std::vector<uint8_t>& data) {
  std::lock_guard<std::mutex> lock(mutex_);
  
  if (status_ != ConnectionStatus::CONNECTED) {
    return false;
  }

  try {
    if (use_ssl_) {
      wss_stream_->binary(true);
      wss_stream_->write(net::buffer(data));
    } else {
      ws_stream_->binary(true);
      ws_stream_->write(net::buffer(data));
    }
    return true;
  } catch (const std::exception& e) {
    UpdateStatus(ConnectionStatus::ERROR, std::string("Send failed: ") + e.what());
    return false;
  }
}

void WebSocketClient::Disconnect() {
  std::lock_guard<std::mutex> lock(mutex_);
  
  if (status_ == ConnectionStatus::DISCONNECTED) {
    return;
  }

  try {
    if (use_ssl_ && wss_stream_) {
      wss_stream_->close(websocket::close_code::normal);
    } else if (ws_stream_) {
      ws_stream_->close(websocket::close_code::normal);
    }
  } catch (...) {
    // Ignore errors during disconnect
  }

  wss_stream_.reset();
  ws_stream_.reset();
  resolver_.reset();
  
  UpdateStatus(ConnectionStatus::DISCONNECTED, "Disconnected");
}

bool WebSocketClient::IsConnected() const {
  std::lock_guard<std::mutex> lock(mutex_);
  return status_ == ConnectionStatus::CONNECTED;
}

ConnectionStatus WebSocketClient::GetStatus() const {
  std::lock_guard<std::mutex> lock(mutex_);
  return status_;
}

void WebSocketClient::SetOnMessageCallback(OnMessageCallback callback) {
  on_message_ = callback;
}

void WebSocketClient::SetOnStatusCallback(OnStatusCallback callback) {
  on_status_ = callback;
}

void WebSocketClient::StartReading() {
  if (status_ == ConnectionStatus::CONNECTED) {
    DoRead();
  }
}

void WebSocketClient::DoRead() {
  if (use_ssl_ && wss_stream_) {
    wss_stream_->async_read(
        buffer_,
        [this](beast::error_code ec, std::size_t bytes_transferred) {
          OnRead(ec, bytes_transferred);
        });
  } else if (ws_stream_) {
    ws_stream_->async_read(
        buffer_,
        [this](beast::error_code ec, std::size_t bytes_transferred) {
          OnRead(ec, bytes_transferred);
        });
  }
}

void WebSocketClient::OnRead(beast::error_code ec, std::size_t bytes_transferred) {
  if (ec) {
    if (ec != websocket::error::closed) {
      UpdateStatus(ConnectionStatus::ERROR, std::string("Read error: ") + ec.message());
    }
    return;
  }

  // Process received message
  if (on_message_) {
    std::string message = beast::buffers_to_string(buffer_.data());
    
    bool is_binary = false;
    if (use_ssl_ && wss_stream_) {
      is_binary = wss_stream_->got_binary();
    } else if (ws_stream_) {
      is_binary = ws_stream_->got_binary();
    }
    
    MessageType type = is_binary ? MessageType::BINARY : MessageType::TEXT;
    on_message_(message, type);
  }

  buffer_.consume(bytes_transferred);

  // Continue reading
  if (status_ == ConnectionStatus::CONNECTED) {
    DoRead();
  }
}

void WebSocketClient::Run() {
  running_ = true;
  io_thread_ = std::thread([this]() {
    io_context_.run();
  });
}

void WebSocketClient::Stop() {
  running_ = false;
  io_context_.stop();
  
  if (io_thread_.joinable()) {
    io_thread_.join();
  }
}

void WebSocketClient::UpdateStatus(ConnectionStatus status, const std::string& message) {
  status_ = status;
  if (on_status_) {
    on_status_(status, message);
  }
}

}  // namespace websocket
