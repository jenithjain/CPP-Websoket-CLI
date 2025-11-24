# Architecture and Design Document

## System Architecture

### High-Level Architecture

```
┌─────────────────────────────────────────────────────────────┐
│                    User Interface Layer                      │
│  ┌────────────────────────────────────────────────────────┐ │
│  │  CLI Handler (cli_handler.cpp)                         │ │
│  │  - Command parsing                                     │ │
│  │  - User interaction                                    │ │
│  │  - Output formatting                                   │ │
│  └────────────┬───────────────────────────────────────────┘ │
└───────────────┼─────────────────────────────────────────────┘
                │
                │ Callbacks
                ▼
┌─────────────────────────────────────────────────────────────┐
│                  Business Logic Layer                        │
│  ┌────────────────────────────────────────────────────────┐ │
│  │  WebSocket Client (websocket_client.cpp)               │ │
│  │  - Connection management                               │ │
│  │  - Message sending (text/binary)                       │ │
│  │  - Message receiving (async)                           │ │
│  │  - Error handling                                      │ │
│  │  - Status management                                   │ │
│  └────────────┬───────────────────────────────────────────┘ │
└───────────────┼─────────────────────────────────────────────┘
                │
                │ Network I/O
                ▼
┌─────────────────────────────────────────────────────────────┐
│                    Network Layer                             │
│  ┌────────────────────────────────────────────────────────┐ │
│  │  Boost.Beast WebSocket                                 │ │
│  │  - WebSocket protocol implementation                   │ │
│  │  - Frame handling                                      │ │
│  └────────────┬───────────────────────────────────────────┘ │
│               │                                              │
│  ┌────────────▼───────────────────────────────────────────┐ │
│  │  Boost.ASIO                                            │ │
│  │  - Asynchronous I/O                                    │ │
│  │  - Event loop                                          │ │
│  └────────────┬───────────────────────────────────────────┘ │
│               │                                              │
│  ┌────────────▼───────────────────────────────────────────┐ │
│  │  OpenSSL                                               │ │
│  │  - SSL/TLS encryption                                  │ │
│  │  - Certificate handling                                │ │
│  └────────────────────────────────────────────────────────┘ │
└─────────────────────────────────────────────────────────────┘
```

## Component Design

### 1. WebSocket Client (`websocket_client.h/cpp`)

**Responsibilities:**
- Manage WebSocket connections (SSL and non-SSL)
- Handle message transmission (text and binary)
- Asynchronous message reception
- Connection lifecycle management
- Error reporting and status updates

**Key Design Patterns:**
- **Callback Pattern**: For asynchronous event handling
- **RAII**: For resource management
- **Strategy Pattern**: Different connection strategies (SSL vs non-SSL)

**Thread Safety:**
- Mutex protection for shared state
- Separate IO thread for asynchronous operations

**State Machine:**
```
DISCONNECTED ──connect()──> CONNECTING ──success──> CONNECTED
     ▲                           │                      │
     │                           │ failure              │
     │                           ▼                      │
     └─────────────────────── ERROR <──────────────────┘
                                                   disconnect()
```

### 2. CLI Handler (`cli_handler.h/cpp`)

**Responsibilities:**
- Parse user commands
- Validate input
- Format output
- Coordinate with WebSocket client
- Handle user interface flow

**Command Processing Flow:**
```
User Input ──> Parse ──> Validate ──> Execute ──> Display Result
                │            │           │
                │            │           └──> WebSocket Client
                │            │
                │            └──> Error Message
                │
                └──> Unknown Command
```

### 3. Main Application (`main.cpp`)

**Responsibilities:**
- Application initialization
- Signal handling (SIGINT, SIGTERM)
- Component wiring
- Graceful shutdown

**Initialization Sequence:**
```
1. Register signal handlers
2. Create WebSocket client
3. Create CLI handler
4. Wire callbacks
5. Start CLI loop
6. Wait for quit command
7. Clean shutdown
```

## Data Flow

### Connection Flow

```
User: "connect wss://echo.websocket.events/.ws"
  │
  ├─> CLI Handler
  │     └─> Parse URL
  │     └─> Extract host, port, path
  │     └─> Call WebSocket Client
  │
  ├─> WebSocket Client
  │     └─> Create SSL context
  │     └─> Resolve hostname (DNS)
  │     └─> Connect TCP socket
  │     └─> Perform SSL handshake
  │     └─> Perform WebSocket handshake
  │     └─> Update status: CONNECTED
  │     └─> Invoke status callback
  │
  └─> CLI Handler
        └─> Display: "Connected successfully"
```

### Message Send Flow

```
User: "send Hello"
  │
  ├─> CLI Handler
  │     └─> Extract message text
  │     └─> Validate (not empty, connected)
  │     └─> Call WebSocket Client::SendText()
  │
  ├─> WebSocket Client
  │     └─> Set text mode
  │     └─> Write to WebSocket stream
  │     └─> Return success/failure
  │
  └─> CLI Handler
        └─> Display: "→ Sent: Hello"
```

### Message Receive Flow (Asynchronous)

```
Server sends message
  │
  ├─> Boost.ASIO event loop
  │     └─> Receive data
  │
  ├─> WebSocket Client::OnRead()
  │     └─> Parse frame
  │     └─> Determine type (text/binary)
  │     └─> Invoke message callback
  │
  └─> CLI Handler::OnMessage()
        └─> Format display
        └─> Print to console
        └─> Display: "← Received: Hello"
```

## Error Handling Strategy

### Error Categories

1. **Network Errors**
   - DNS resolution failure
   - Connection timeout
   - Connection refused
   - Network unreachable

2. **SSL/TLS Errors**
   - Handshake failure
   - Certificate validation failure
   - Protocol mismatch

3. **WebSocket Errors**
   - Handshake rejection
   - Protocol violations
   - Connection closed by peer

4. **Application Errors**
   - Invalid user input
   - State violations (e.g., send when not connected)

### Error Handling Flow

```
Error Occurs
  │
  ├─> Catch exception
  │     └─> Log error details
  │     └─> Update status to ERROR
  │     └─> Invoke status callback
  │
  ├─> CLI Handler
  │     └─> Display user-friendly message
  │     └─> Maintain application state
  │
  └─> Recovery (if possible)
        └─> Cleanup resources
        └─> Reset to DISCONNECTED state
```

## Build System Architecture

### GN Build Structure

```
.gn (root config)
  │
  ├─> build/BUILDCONFIG.gn (global config)
  │     ├─> Compiler settings
  │     ├─> Build flags
  │     └─> Toolchain selection
  │
  ├─> build/BUILD.gn (shared configs)
  │     ├─> compiler_defaults
  │     ├─> debug config
  │     ├─> release config
  │     └─> runtime_library
  │
  ├─> build/toolchain/BUILD.gn (toolchain def)
  │     ├─> GCC toolchain
  │     └─> Clang toolchain
  │
  ├─> BUILD.gn (root targets)
  │     ├─> default group
  │     ├─> tests group
  │     └─> all group
  │
  ├─> src/BUILD.gn (source targets)
  │     └─> websocket_client executable
  │
  └─> tests/BUILD.gn (test targets)
        └─> websocket_tests executable
```

### Build Process Flow

```
gn gen out/Debug
  │
  ├─> Read .gn
  ├─> Process BUILDCONFIG.gn
  ├─> Evaluate build arguments
  ├─> Process BUILD.gn files
  ├─> Resolve dependencies
  └─> Generate Ninja files
        │
        └─> ninja -C out/Debug
              │
              ├─> Compile .cpp files
              ├─> Link object files
              └─> Generate executable
```

## Threading Model

### Main Thread
- User input handling
- Command processing
- Output display

### IO Thread
- Asynchronous network I/O
- Event loop (io_context.run())
- Callback invocation

### Synchronization
```
┌──────────────┐         Mutex          ┌──────────────┐
│  Main Thread │ <───────────────────> │  IO Thread   │
│              │                        │              │
│ - User Input │                        │ - Network I/O│
│ - Display    │                        │ - Callbacks  │
└──────────────┘                        └──────────────┘
```

## Memory Management

### Resource Ownership

**Smart Pointers Used:**
- `std::unique_ptr`: For exclusive ownership (streams, resolver)
- `std::shared_ptr`: For shared ownership (client instance between main and CLI)

**RAII Principles:**
- Automatic cleanup on exception
- No manual memory management
- Destructors handle cleanup

**Resource Lifecycle:**
```
Create ──> Use ──> Destroy
  │                   │
  └─> Exception ──────┘
        (automatic cleanup)
```

## Performance Considerations

### Asynchronous I/O
- Non-blocking operations
- Event-driven architecture
- Efficient resource utilization

### Buffer Management
- `beast::flat_buffer` for efficient memory usage
- Automatic buffer growth
- Minimal allocations

### Connection Pooling
- Single connection model (per CLI instance)
- Reuse of SSL context
- Efficient socket management

## Security Considerations

### SSL/TLS Implementation
- TLSv1.2 or higher
- Certificate verification (configurable)
- Secure random number generation

### Input Validation
- URL validation
- Command validation
- Message size limits (implicit via buffer)

### Error Information Disclosure
- Detailed errors for debugging
- Consider sanitizing for production

## Testing Strategy

### Unit Tests Coverage

1. **Connection Tests**
   - Valid connection
   - Invalid connection
   - SSL connection
   - Connection timeout

2. **Message Tests**
   - Send text message
   - Send binary message
   - Receive echo
   - Message type validation

3. **Error Handling Tests**
   - Send without connection
   - Invalid server
   - Network errors
   - State violations

4. **Lifecycle Tests**
   - Connect-disconnect cycle
   - Multiple connections
   - Graceful shutdown

### Test Architecture
```
Test Main
  │
  ├─> TestResult (custom framework)
  │
  ├─> Test Cases
  │     ├─> TestClientCreation()
  │     ├─> TestConnectionToEchoServer()
  │     ├─> TestSendTextMessage()
  │     ├─> TestSendBinaryMessage()
  │     ├─> TestDisconnection()
  │     ├─> TestInvalidConnection()
  │     └─> TestSendWithoutConnection()
  │
  └─> Summary Report
```

## Extension Points

### Easy to Add:

1. **New Commands**
   - Add handler method in CLIHandler
   - Update command processing
   - Update help text

2. **Additional Protocols**
   - Abstract WebSocket interface
   - Implement different protocols
   - Factory pattern for creation

3. **Configuration Files**
   - Add config parser
   - Load settings at startup
   - Override with CLI args

4. **Logging Framework**
   - Abstract logging interface
   - Implement different loggers
   - Configurable log levels

5. **Connection Pooling**
   - Maintain multiple connections
   - Connection manager class
   - Load balancing

## Code Quality Metrics

### Maintainability
- **Modular Design**: Each component has single responsibility
- **Low Coupling**: Interfaces through callbacks
- **High Cohesion**: Related functionality grouped

### Readability
- Clear naming conventions
- Comprehensive comments
- Consistent formatting

### Testability
- Mockable interfaces
- Dependency injection
- Isolated components

---

**Document Version**: 1.0  
**Last Updated**: November 2025
