#include "cli_handler.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <iomanip>

namespace cli {

CLIHandler::CLIHandler(std::shared_ptr<websocket::WebSocketClient> client)
    : client_(client), running_(false) {
  // Set up callbacks
  client_->SetOnMessageCallback(
      [this](const std::string& msg, websocket::MessageType type) {
        OnMessage(msg, type);
      });
  
  client_->SetOnStatusCallback(
      [this](websocket::ConnectionStatus status, const std::string& msg) {
        OnStatus(status, msg);
      });
}

CLIHandler::~CLIHandler() {
  Stop();
}

void CLIHandler::Start() {
  running_ = true;
  PrintWelcome();
  
  std::string input;
  while (running_) {
    std::cout << "\n> ";
    std::getline(std::cin, input);
    
    if (!input.empty()) {
      ProcessCommand(input);
    }
  }
}

void CLIHandler::Stop() {
  running_ = false;
}

void CLIHandler::PrintWelcome() {
  std::cout << "\n";
  std::cout << "╔══════════════════════════════════════════════════════╗\n";
  std::cout << "║       WebSocket Client - Interactive CLI            ║\n";
  std::cout << "║              (C++ Implementation)                    ║\n";
  std::cout << "╚══════════════════════════════════════════════════════╝\n";
  std::cout << "\nType 'help' to see available commands.\n";
}

void CLIHandler::PrintHelp() {
  std::cout << "\n┌─────────────────────────────────────────────────────┐\n";
  std::cout << "│ Available Commands:                                 │\n";
  std::cout << "├─────────────────────────────────────────────────────┤\n";
  std::cout << "│ connect [url]  - Connect to WebSocket server       │\n";
  std::cout << "│                  Default: wss://echo.websocket.     │\n";
  std::cout << "│                          events/.ws                 │\n";
  std::cout << "│ disconnect     - Disconnect from server             │\n";
  std::cout << "│ send <message> - Send text message                  │\n";
  std::cout << "│ binary <hex>   - Send binary data (hex format)      │\n";
  std::cout << "│ status         - Show connection status             │\n";
  std::cout << "│ help           - Show this help message             │\n";
  std::cout << "│ quit           - Exit the application               │\n";
  std::cout << "└─────────────────────────────────────────────────────┘\n";
  
  std::cout << "\nExample usage:\n";
  std::cout << "  > connect\n";
  std::cout << "  > send Hello, WebSocket!\n";
  std::cout << "  > binary 48656c6c6f  (sends 'Hello' as binary)\n";
  std::cout << "  > status\n";
  std::cout << "  > disconnect\n";
}

void CLIHandler::ProcessCommand(const std::string& input) {
  std::istringstream iss(input);
  std::string command;
  iss >> command;
  
  // Convert command to lowercase
  std::transform(command.begin(), command.end(), command.begin(), ::tolower);
  
  // Get the rest of the input as arguments
  std::string args;
  std::getline(iss, args);
  if (!args.empty() && args[0] == ' ') {
    args = args.substr(1);
  }
  
  if (command == "connect") {
    HandleConnect(args);
  } else if (command == "disconnect") {
    HandleDisconnect();
  } else if (command == "send") {
    HandleSend(args);
  } else if (command == "binary") {
    HandleSendBinary(args);
  } else if (command == "status") {
    HandleStatus();
  } else if (command == "help") {
    HandleHelp();
  } else if (command == "quit" || command == "exit") {
    HandleQuit();
  } else {
    std::cout << "Unknown command: " << command << "\n";
    std::cout << "Type 'help' for available commands.\n";
  }
}

void CLIHandler::HandleConnect(const std::string& args) {
  std::string url = args.empty() ? "wss://echo.websocket.events/.ws" : args;
  
  // Parse URL (simplified parser)
  bool use_ssl = (url.find("wss://") == 0);
  std::string host, port, path;
  
  if (use_ssl) {
    url = url.substr(6);  // Remove "wss://"
    port = "443";
  } else if (url.find("ws://") == 0) {
    url = url.substr(5);  // Remove "ws://"
    port = "80";
  } else {
    std::cout << "Invalid URL format. Use ws:// or wss://\n";
    return;
  }
  
  // Extract host and path
  size_t slash_pos = url.find('/');
  if (slash_pos != std::string::npos) {
    host = url.substr(0, slash_pos);
    path = url.substr(slash_pos);
  } else {
    host = url;
    path = "/";
  }
  
  // Extract port if specified
  size_t colon_pos = host.find(':');
  if (colon_pos != std::string::npos) {
    port = host.substr(colon_pos + 1);
    host = host.substr(0, colon_pos);
  }
  
  std::cout << "Connecting to " << (use_ssl ? "wss://" : "ws://") 
            << host << ":" << port << path << "...\n";
  
  if (client_->Connect(host, port, path, use_ssl)) {
    current_server_ = (use_ssl ? "wss://" : "ws://") + host + ":" + port + path;
    client_->StartReading();
    client_->Run();
  }
}

void CLIHandler::HandleDisconnect() {
  if (!client_->IsConnected()) {
    std::cout << "Not connected to any server.\n";
    return;
  }
  
  client_->Disconnect();
  client_->Stop();
  current_server_.clear();
}

void CLIHandler::HandleSend(const std::string& message) {
  if (!client_->IsConnected()) {
    std::cout << "Not connected. Use 'connect' first.\n";
    return;
  }
  
  if (message.empty()) {
    std::cout << "Message cannot be empty.\n";
    return;
  }
  
  if (client_->SendText(message)) {
    std::cout << "→ Sent: " << message << "\n";
  } else {
    std::cout << "Failed to send message.\n";
  }
}

void CLIHandler::HandleSendBinary(const std::string& args) {
  if (!client_->IsConnected()) {
    std::cout << "Not connected. Use 'connect' first.\n";
    return;
  }
  
  if (args.empty()) {
    std::cout << "Binary data cannot be empty. Provide hex string.\n";
    return;
  }
  
  // Convert hex string to bytes
  std::vector<uint8_t> data;
  std::string hex = args;
  hex.erase(std::remove_if(hex.begin(), hex.end(), ::isspace), hex.end());
  
  if (hex.length() % 2 != 0) {
    std::cout << "Invalid hex string (odd length).\n";
    return;
  }
  
  try {
    for (size_t i = 0; i < hex.length(); i += 2) {
      std::string byte_str = hex.substr(i, 2);
      uint8_t byte = static_cast<uint8_t>(std::stoi(byte_str, nullptr, 16));
      data.push_back(byte);
    }
    
    if (client_->SendBinary(data)) {
      std::cout << "→ Sent binary data (" << data.size() << " bytes): " << args << "\n";
    } else {
      std::cout << "Failed to send binary data.\n";
    }
  } catch (...) {
    std::cout << "Invalid hex string format.\n";
  }
}

void CLIHandler::HandleStatus() {
  auto status = client_->GetStatus();
  std::cout << "\n┌─────────────────────────────────┐\n";
  std::cout << "│ Connection Status               │\n";
  std::cout << "├─────────────────────────────────┤\n";
  std::cout << "│ Status: ";
  
  switch (status) {
    case websocket::ConnectionStatus::CONNECTED:
      std::cout << "CONNECTED           │\n";
      std::cout << "│ Server: " << std::left << std::setw(23) << current_server_ << "│\n";
      break;
    case websocket::ConnectionStatus::CONNECTING:
      std::cout << "CONNECTING          │\n";
      break;
    case websocket::ConnectionStatus::DISCONNECTED:
      std::cout << "DISCONNECTED        │\n";
      break;
    case websocket::ConnectionStatus::ERROR:
      std::cout << "ERROR               │\n";
      break;
  }
  
  std::cout << "└─────────────────────────────────┘\n";
}

void CLIHandler::HandleHelp() {
  PrintHelp();
}

void CLIHandler::HandleQuit() {
  std::cout << "\nShutting down...\n";
  
  if (client_->IsConnected()) {
    std::cout << "Disconnecting from server...\n";
    HandleDisconnect();
  }
  
  std::cout << "Goodbye!\n";
  running_ = false;
}

void CLIHandler::OnMessage(const std::string& message, websocket::MessageType type) {
  if (type == websocket::MessageType::TEXT) {
    std::cout << "\n← Received (text): " << message << "\n> " << std::flush;
  } else {
    std::cout << "\n← Received (binary): ";
    for (char c : message) {
      std::cout << std::hex << std::setw(2) << std::setfill('0') 
                << static_cast<int>(static_cast<uint8_t>(c)) << " ";
    }
    std::cout << std::dec << "\n> " << std::flush;
  }
}

void CLIHandler::OnStatus(websocket::ConnectionStatus status, const std::string& message) {
  std::cout << "\n[Status] " << message << "\n> " << std::flush;
}

}  // namespace cli
