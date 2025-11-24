#ifndef WEBSOCKET_CLIENT_H_
#define WEBSOCKET_CLIENT_H_

#include <boost/asio.hpp>
#include <boost/asio/ssl.hpp>
#include <boost/beast.hpp>
#include <boost/beast/ssl.hpp>
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace websocket {

namespace beast = boost::beast;
namespace http = beast::http;
namespace websocket = beast::websocket;
namespace net = boost::asio;
namespace ssl = boost::asio::ssl;
using tcp = boost::asio::ip::tcp;

// Message types for binary/text support
enum class MessageType {
  TEXT,
  BINARY
};

// Connection status
enum class ConnectionStatus {
  DISCONNECTED,
  CONNECTING,
  CONNECTED,
  ERROR
};

// Callback type definitions
using OnMessageCallback = std::function<void(const std::string&, MessageType)>;
using OnStatusCallback = std::function<void(ConnectionStatus, const std::string&)>;

// Stream operator for ConnectionStatus
inline const char* ToString(ConnectionStatus status) {
  switch (status) {
    case ConnectionStatus::DISCONNECTED: return "DISCONNECTED";
    case ConnectionStatus::CONNECTING: return "CONNECTING";
    case ConnectionStatus::CONNECTED: return "CONNECTED";
    case ConnectionStatus::ERROR: return "ERROR";
    default: return "UNKNOWN";
  }
}

inline std::ostream& operator<<(std::ostream& os, ConnectionStatus status) {
  return os << ToString(status);
}

class WebSocketClient {
 public:
  WebSocketClient();
  ~WebSocketClient();

  // Delete copy constructor and assignment operator
  WebSocketClient(const WebSocketClient&) = delete;
  WebSocketClient& operator=(const WebSocketClient&) = delete;

  // Connect to WebSocket server
  bool Connect(const std::string& host, 
               const std::string& port,
               const std::string& path,
               bool use_ssl = true);

  // Send text message
  bool SendText(const std::string& message);

  // Send binary message
  bool SendBinary(const std::vector<uint8_t>& data);

  // Disconnect from server
  void Disconnect();

  // Check if connected
  bool IsConnected() const;

  // Get connection status
  ConnectionStatus GetStatus() const;

  // Set callbacks
  void SetOnMessageCallback(OnMessageCallback callback);
  void SetOnStatusCallback(OnStatusCallback callback);

  // Start async message reading (runs in background)
  void StartReading();

  // Run the IO context (blocking call)
  void Run();

  // Stop the IO context
  void Stop();

 private:
  void DoRead();
  void OnRead(beast::error_code ec, std::size_t bytes_transferred);
  void UpdateStatus(ConnectionStatus status, const std::string& message = "");

  net::io_context io_context_;
  ssl::context ssl_context_;
  
  std::unique_ptr<tcp::resolver> resolver_;
  std::unique_ptr<websocket::stream<beast::ssl_stream<tcp::socket>>> wss_stream_;
  std::unique_ptr<websocket::stream<tcp::socket>> ws_stream_;
  
  beast::flat_buffer buffer_;
  
  ConnectionStatus status_;
  bool use_ssl_;
  std::string host_;
  
  OnMessageCallback on_message_;
  OnStatusCallback on_status_;
  
  mutable std::mutex mutex_;
  std::thread io_thread_;
  bool running_;
};

}  // namespace websocket

#endif  // WEBSOCKET_CLIENT_H_
