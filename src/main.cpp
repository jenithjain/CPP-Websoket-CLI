#include <iostream>
#include <memory>
#include <csignal>
#include "websocket_client.h"
#include "cli_handler.h"

// Global pointer for signal handling
std::shared_ptr<websocket::WebSocketClient> g_client;
std::shared_ptr<cli::CLIHandler> g_cli;

void SignalHandler(int signal) {
  std::cout << "\n\nReceived interrupt signal (" << signal << "). Shutting down...\n";
  
  if (g_cli) {
    g_cli->Stop();
  }
  
  if (g_client && g_client->IsConnected()) {
    std::cout << "Disconnecting...\n";
    g_client->Disconnect();
    g_client->Stop();
  }
  
  std::exit(signal);
}

int main(int argc, char* argv[]) {
  // Install signal handlers for graceful shutdown
  std::signal(SIGINT, SignalHandler);
  std::signal(SIGTERM, SignalHandler);

  try {
    // Create WebSocket client
    g_client = std::make_shared<websocket::WebSocketClient>();
    
    // Create CLI handler
    g_cli = std::make_shared<cli::CLIHandler>(g_client);
    
    // Start the CLI interface
    g_cli->Start();
    
    // Clean shutdown
    if (g_client->IsConnected()) {
      g_client->Disconnect();
      g_client->Stop();
    }
    
    return 0;
    
  } catch (const std::exception& e) {
    std::cerr << "Fatal error: " << e.what() << std::endl;
    return 1;
  }
}
