#include "../src/websocket_client.h"
#include "test_helpers.h"
#include <chrono>
#include <thread>

using namespace websocket;
using namespace testing;

void TestClientCreation(TestResult& result) {
  try {
    WebSocketClient client;
    ASSERT_FALSE(client.IsConnected(), result, "Client initially disconnected");
    ASSERT_EQ(ConnectionStatus::DISCONNECTED, client.GetStatus(), result, 
              "Initial status is DISCONNECTED");
  } catch (const std::exception& e) {
    result.Fail("TestClientCreation", std::string("Exception: ") + e.what());
  }
}

void TestConnectionToEchoServer(TestResult& result) {
  try {
    WebSocketClient client;
    
    // Test connection to Postman echo server
    bool connected = client.Connect(
        "ws.postman-echo.com",
        "443",
        "/raw",
        true  // Use SSL
    );
    
    ASSERT_TRUE(connected, result, "Connection to echo server successful");
    ASSERT_TRUE(client.IsConnected(), result, "Client reports connected");
    ASSERT_EQ(ConnectionStatus::CONNECTED, client.GetStatus(), result,
              "Status is CONNECTED");
    
    // Clean disconnect
    client.Disconnect();
    ASSERT_FALSE(client.IsConnected(), result, "Client disconnected successfully");
    
  } catch (const std::exception& e) {
    result.Fail("TestConnectionToEchoServer", std::string("Exception: ") + e.what());
  }
}

void TestSendTextMessage(TestResult& result) {
  try {
    WebSocketClient client;
    
    bool message_received = false;
    std::string received_message;
    
    client.SetOnMessageCallback([&](const std::string& msg, MessageType type) {
      message_received = true;
      received_message = msg;
    });
    
    // Connect to Postman echo server
    if (!client.Connect("ws.postman-echo.com", "443", "/raw", true)) {
      result.Fail("TestSendTextMessage", "Failed to connect");
      return;
    }
    
    client.StartReading();
    client.Run();
    
    // Send message
    std::string test_message = "Hello, WebSocket!";
    bool sent = client.SendText(test_message);
    ASSERT_TRUE(sent, result, "Message sent successfully");
    
    // Wait for echo response
    std::this_thread::sleep_for(std::chrono::seconds(2));
    
    ASSERT_TRUE(message_received, result, "Echo message received");
    ASSERT_EQ(test_message, received_message, result, 
              "Received message matches sent message");
    
    client.Disconnect();
    client.Stop();
    
  } catch (const std::exception& e) {
    result.Fail("TestSendTextMessage", std::string("Exception: ") + e.what());
  }
}

void TestSendBinaryMessage(TestResult& result) {
  try {
    WebSocketClient client;
    
    bool message_received = false;
    std::vector<uint8_t> received_data;
    
    client.SetOnMessageCallback([&](const std::string& msg, MessageType type) {
      if (type == MessageType::BINARY) {
        message_received = true;
        received_data.assign(msg.begin(), msg.end());
      }
    });
    
    // Connect to Postman echo server
    if (!client.Connect("ws.postman-echo.com", "443", "/raw", true)) {
      result.Fail("TestSendBinaryMessage", "Failed to connect");
      return;
    }
    
    client.StartReading();
    client.Run();
    
    // Send binary data
    std::vector<uint8_t> test_data = {0x48, 0x65, 0x6C, 0x6C, 0x6F};  // "Hello"
    bool sent = client.SendBinary(test_data);
    ASSERT_TRUE(sent, result, "Binary message sent successfully");
    
    // Wait for echo response
    std::this_thread::sleep_for(std::chrono::seconds(2));
    
    ASSERT_TRUE(message_received, result, "Echo binary message received");
    ASSERT_EQ(test_data.size(), received_data.size(), result,
              "Received data size matches");
    
    client.Disconnect();
    client.Stop();
    
  } catch (const std::exception& e) {
    result.Fail("TestSendBinaryMessage", std::string("Exception: ") + e.what());
  }
}

void TestDisconnection(TestResult& result) {
  try {
    WebSocketClient client;
    
    // Connect to Postman echo server
    client.Connect("ws.postman-echo.com", "443", "/raw", true);
    ASSERT_TRUE(client.IsConnected(), result, "Connected before disconnect");
    
    // Disconnect
    client.Disconnect();
    ASSERT_FALSE(client.IsConnected(), result, "Disconnected after disconnect");
    ASSERT_EQ(ConnectionStatus::DISCONNECTED, client.GetStatus(), result,
              "Status is DISCONNECTED after disconnect");
    
  } catch (const std::exception& e) {
    result.Fail("TestDisconnection", std::string("Exception: ") + e.what());
  }
}

void TestInvalidConnection(TestResult& result) {
  try {
    WebSocketClient client;
    
    // Try to connect to invalid server
    bool connected = client.Connect(
        "invalid.server.that.does.not.exist.com",
        "443",
        "/",
        true
    );
    
    ASSERT_FALSE(connected, result, "Connection to invalid server failed as expected");
    ASSERT_FALSE(client.IsConnected(), result, "Client not connected after failed attempt");
    
  } catch (const std::exception& e) {
    result.Fail("TestInvalidConnection", std::string("Exception: ") + e.what());
  }
}

void TestSendWithoutConnection(TestResult& result) {
  try {
    WebSocketClient client;
    
    // Try to send without connecting
    bool sent = client.SendText("This should fail");
    ASSERT_FALSE(sent, result, "Send fails when not connected");
    
  } catch (const std::exception& e) {
    result.Fail("TestSendWithoutConnection", std::string("Exception: ") + e.what());
  }
}

int main() {
  std::cout << "Running WebSocket Client Tests\n";
  std::cout << "========================================\n\n";
  
  TestResult result;
  
  std::cout << "Test 1: Client Creation\n";
  TestClientCreation(result);
  
  std::cout << "\nTest 2: Connection to Echo Server\n";
  TestConnectionToEchoServer(result);
  
  std::cout << "\nTest 3: Send Text Message\n";
  TestSendTextMessage(result);
  
  std::cout << "\nTest 4: Send Binary Message\n";
  TestSendBinaryMessage(result);
  
  std::cout << "\nTest 5: Disconnection\n";
  TestDisconnection(result);
  
  std::cout << "\nTest 6: Invalid Connection\n";
  TestInvalidConnection(result);
  
  std::cout << "\nTest 7: Send Without Connection\n";
  TestSendWithoutConnection(result);
  
  result.PrintSummary();
  
  return result.AllPassed() ? 0 : 1;
}
