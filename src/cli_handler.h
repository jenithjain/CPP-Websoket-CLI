#ifndef CLI_HANDLER_H_
#define CLI_HANDLER_H_

#include <memory>
#include <string>
#include "websocket_client.h"

namespace cli {

class CLIHandler {
 public:
  explicit CLIHandler(std::shared_ptr<websocket::WebSocketClient> client);
  ~CLIHandler();

  // Start the CLI interface
  void Start();

  // Stop the CLI
  void Stop();

 private:
  void PrintWelcome();
  void PrintHelp();
  void ProcessCommand(const std::string& input);
  
  // Command handlers
  void HandleConnect(const std::string& args);
  void HandleDisconnect();
  void HandleSend(const std::string& message);
  void HandleSendBinary(const std::string& args);
  void HandleStatus();
  void HandleHelp();
  void HandleQuit();

  // Callbacks for WebSocket events
  void OnMessage(const std::string& message, websocket::MessageType type);
  void OnStatus(websocket::ConnectionStatus status, const std::string& message);

  std::shared_ptr<websocket::WebSocketClient> client_;
  bool running_;
  std::string current_server_;
};

}  // namespace cli

#endif  // CLI_HANDLER_H_
