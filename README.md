# WebSocket Client - C++ Implementation

A feature-rich WebSocket client implementation in C++ using the GN build system, demonstrating modern C++ practices and network programming capabilities.

## 🎯 Project Overview

This project implements a fully-functional WebSocket client with the following features:

- ✅ **Secure WebSocket connections (WSS)** - SSL/TLS support via Boost.Beast
- ✅ **Text and Binary message support** - Dual message format handling
- ✅ **Interactive CLI** - User-friendly command-line interface
- ✅ **GN Build System** - Professional build configuration with debug/release modes
- ✅ **GCC and Clang support** - Multi-compiler compatibility
- ✅ **Comprehensive error handling** - Graceful connection management
- ✅ **Unit tests** - Test coverage for critical components
- ✅ **Clean architecture** - Modular design with separation of concerns

## 📁 Project Structure

```
CPP project/
├── .gn                          # Root GN configuration
├── BUILD.gn                     # Root build targets
├── README.md                    # This file
├── build/
│   ├── BUILDCONFIG.gn          # Build configuration
│   ├── BUILD.gn                # Compiler configs
│   └── toolchain/
│       └── BUILD.gn            # Toolchain definitions
├── src/
│   ├── BUILD.gn                # Source build targets
│   ├── main.cpp                # Application entry point
│   ├── websocket_client.h      # WebSocket client header
│   ├── websocket_client.cpp    # WebSocket implementation
│   ├── cli_handler.h           # CLI interface header
│   └── cli_handler.cpp         # CLI implementation
└── tests/
    ├── BUILD.gn                # Test build targets
    ├── test_helpers.h          # Testing utilities
    └── websocket_tests.cpp     # Unit tests
```

## 🛠️ Prerequisites

### Required Dependencies

1. **GN (Generate Ninja)**
   - Download from: https://gn.googlesource.com/gn/
   - Or install via package manager

2. **Ninja Build**
   ```bash
   # Ubuntu/Debian
   sudo apt-get install ninja-build

   # macOS
   brew install ninja

   # Windows
   choco install ninja
   ```

3. **Boost Libraries** (v1.70 or higher)
   ```bash
   # Ubuntu/Debian
   sudo apt-get install libboost-all-dev

   # macOS
   brew install boost

   # Windows
   # Download from: https://www.boost.org/
   ```

4. **OpenSSL**
   ```bash
   # Ubuntu/Debian
   sudo apt-get install libssl-dev

   # macOS
   brew install openssl

   # Windows
   # Install via vcpkg or download from: https://www.openssl.org/
   ```

5. **C++ Compiler**
   - GCC 7+ or Clang 6+
   - C++17 support required

## 🚀 Building the Project

### 1. Generate Build Files

```bash
# Navigate to project directory
cd "d:\CPP project"

# Generate build files for debug mode (default)
gn gen out/Debug

# Generate build files for release mode
gn gen out/Release --args="is_debug=false"

# Use Clang instead of GCC
gn gen out/Debug --args="compiler=\"clang\""
```

### 2. Compile the Application

```bash
# Build the main application
ninja -C out/Debug websocket_client

# Or for release mode
ninja -C out/Release websocket_client
```

### 3. Build Tests

```bash
# Build test suite
ninja -C out/Debug websocket_tests
```

### 4. Build Everything

```bash
# Build all targets (application + tests)
ninja -C out/Debug all
```

## 🎮 Running the Application

### Start the Client

```bash
# Debug build
./out/Debug/websocket_client

# Release build
./out/Release/websocket_client
```

### Available Commands

Once the application starts, you'll see an interactive CLI:

```
╔══════════════════════════════════════════════════════╗
║       WebSocket Client - Interactive CLI            ║
║              (C++ Implementation)                    ║
╚══════════════════════════════════════════════════════╝

Type 'help' to see available commands.

> 
```

**Command Reference:**

| Command | Description | Example |
|---------|-------------|---------|
| `connect [url]` | Connect to WebSocket server | `connect` (uses default)<br>`connect wss://echo.websocket.events/.ws` |
| `disconnect` | Disconnect from server | `disconnect` |
| `send <message>` | Send text message | `send Hello, World!` |
| `binary <hex>` | Send binary data | `binary 48656c6c6f` |
| `status` | Show connection status | `status` |
| `help` | Display help information | `help` |
| `quit` | Exit the application | `quit` |

### Usage Examples

#### Example 1: Basic Echo Test

```
> connect
Connecting to wss://echo.websocket.events:443/.ws...
[Status] Connected successfully

> send Hello, WebSocket!
→ Sent: Hello, WebSocket!

← Received (text): Hello, WebSocket!

> disconnect
[Status] Disconnected

> quit
```

#### Example 2: Binary Message

```
> connect

> binary 48656c6c6f
→ Sent binary data (5 bytes): 48656c6c6f

← Received (binary): 48 65 6c 6c 6f

> quit
```

#### Example 3: Custom Server

```
> connect wss://echo.websocket.org

> send Testing custom server
→ Sent: Testing custom server

← Received (text): Testing custom server

> quit
```

## 🧪 Running Tests

```bash
# Run the test suite
./out/Debug/websocket_tests
```

**Expected Output:**

```
Running WebSocket Client Tests
========================================

Test 1: Client Creation
[PASS] Client initially disconnected
[PASS] Initial status is DISCONNECTED

Test 2: Connection to Echo Server
[PASS] Connection to echo server successful
[PASS] Client reports connected
[PASS] Status is CONNECTED
[PASS] Client disconnected successfully

...

========================================
Test Summary:
  Passed: 15
  Failed: 0
  Total:  15
========================================
```

## 🏗️ Architecture Design

### Component Overview

```
┌──────────────────────────────────────────┐
│          main.cpp (Entry Point)          │
│  - Signal handling                       │
│  - Application lifecycle                 │
└──────────────┬───────────────────────────┘
               │
               ├─────────────────┬──────────────────┐
               │                 │                  │
    ┌──────────▼─────────┐  ┌───▼──────────────┐  │
    │   CLI Handler      │  │  WebSocket       │  │
    │                    │  │  Client          │  │
    │  - User input      │◄─┤                  │  │
    │  - Command parse   │  │  - Connection    │  │
    │  - Display output  │  │  - Send/Receive  │  │
    └────────────────────┘  │  - SSL/TLS       │  │
                            │  - Binary/Text   │  │
                            └──────┬───────────┘  │
                                   │              │
                            ┌──────▼──────────┐   │
                            │  Boost.Beast    │   │
                            │  Boost.ASIO     │   │
                            │  OpenSSL        │   │
                            └─────────────────┘   │
                                                  │
                            ┌─────────────────────▼──┐
                            │   Unit Tests           │
                            │  - Connection tests    │
                            │  - Message tests       │
                            │  - Error handling      │
                            └────────────────────────┘
```

### Class Responsibilities

**`WebSocketClient`** (`websocket_client.h/cpp`)
- Manages WebSocket connections (SSL and non-SSL)
- Handles message sending (text and binary)
- Asynchronous message receiving
- Connection lifecycle management
- Error handling and status reporting

**`CLIHandler`** (`cli_handler.h/cpp`)
- User interaction and command processing
- Input parsing and validation
- Output formatting and display
- Command execution coordination

**`main.cpp`**
- Application entry point
- Signal handling (SIGINT, SIGTERM)
- Component initialization
- Graceful shutdown

## 🔧 Build System Details

### GN Configuration Highlights

1. **Debug vs Release Builds**
   - Debug: `-g -O0` with debug symbols
   - Release: `-O3` with optimizations

2. **Compiler Flags**
   - `-Wall -Wextra -Wpedantic` for warnings
   - `-std=c++17` for C++17 features
   - `-pthread` for threading support

3. **Toolchain Support**
   - GCC (default)
   - Clang (via `compiler="clang"`)

### Build Arguments

```bash
# View available build arguments
gn args out/Debug --list

# Common configurations
gn gen out/Debug --args="is_debug=true compiler=\"gcc\""
gn gen out/Release --args="is_debug=false compiler=\"clang\""
```

## 🎁 Bonus Features Implemented

### 1. ✅ SSL/TLS Support
- Secure WebSocket connections (WSS)
- OpenSSL integration
- Certificate verification support

### 2. ✅ Binary Message Format
- Send and receive binary data
- Hex string input format for CLI
- Automatic message type detection

### 3. ✅ Multi-Compiler Support
- GCC compatibility
- Clang compatibility
- Configurable via GN build args

## 🐛 Error Handling

The application handles various error scenarios:

- **Connection failures** - Timeout, DNS resolution, network errors
- **Invalid URLs** - Malformed WebSocket URLs
- **SSL/TLS errors** - Certificate issues, handshake failures
- **Send failures** - Disconnected state, network interruption
- **Graceful shutdown** - SIGINT/SIGTERM signal handling

## 📊 Testing Strategy

### Test Coverage

1. **Client Creation** - Basic initialization
2. **Connection Tests** - Valid and invalid connections
3. **Message Sending** - Text and binary messages
4. **Echo Verification** - Round-trip message validation
5. **Disconnection** - Clean disconnection handling
6. **Error Cases** - Invalid operations, error recovery

### Running Specific Tests

Tests are integrated into the binary. Run the entire suite:

```bash
./out/Debug/websocket_tests
```

## 🎬 Video Demonstration Guide

### Loom Video Content (Suggested Structure)

1. **Introduction** (30 seconds)
   - Project overview
   - Technologies used

2. **Code Walkthrough** (3-4 minutes)
   - Show project structure
   - Explain `websocket_client.cpp` - connection logic
   - Explain `cli_handler.cpp` - user interface
   - Show `main.cpp` - application flow
   - Highlight bonus features (SSL, binary, multi-compiler)

3. **Build Process** (1-2 minutes)
   - Generate build files with GN
   - Compile with Ninja
   - Show both debug and release builds

4. **Running Demo** (2-3 minutes)
   - Connect to echo server
   - Send text messages
   - Send binary data (hex format)
   - Show status command
   - Demonstrate graceful disconnection

5. **Testing** (1 minute)
   - Run unit tests
   - Show test results

6. **Conclusion** (30 seconds)
   - Summarize implementation
   - Highlight completed requirements

### Recording Commands

```bash
# 1. Show project structure
ls -R

# 2. Generate build files
gn gen out/Debug
gn gen out/Release --args="is_debug=false"

# 3. Build application
ninja -C out/Debug websocket_client

# 4. Build tests
ninja -C out/Debug websocket_tests

# 5. Run tests
./out/Debug/websocket_tests

# 6. Run application
./out/Debug/websocket_client

# In the CLI:
connect
send Hello from my C++ WebSocket Client!
binary 48656c6c6f576f726c64
status
disconnect
quit
```

## 📝 Design Decisions

### Why Boost.Beast?

- **Standard-compliant** - Follows WebSocket RFC 6455
- **Well-maintained** - Active development
- **SSL support** - Native OpenSSL integration
- **Asynchronous** - Efficient I/O handling
- **Header-only option** - Easy integration

### Why Custom CLI vs CLI11?

While CLI11 is excellent for argument parsing, a custom CLI was implemented to:
- Demonstrate C++ design skills
- Provide interactive command processing
- Show understanding of user interface design
- Maintain simplicity without external CLI dependencies

### GN Build System

- **Industry-standard** - Used by Chrome, Fuchsia
- **Fast builds** - Ninja backend
- **Flexible configuration** - Easy debug/release switching
- **Scalable** - Handles large projects efficiently

## 🔒 Security Considerations

1. **SSL/TLS Verification**
   - Currently set to `verify_none` for testing
   - **Production**: Change to `verify_peer` and load CA certificates

2. **Input Validation**
   - URL parsing validation
   - Hex string format validation
   - Message size limits (consider adding)

3. **Error Disclosure**
   - Detailed errors for debugging
   - **Production**: Sanitize error messages

## 🚀 Future Enhancements

Potential improvements for a production system:

- [ ] Automatic reconnection with exponential backoff
- [ ] Message queuing for offline periods
- [ ] Configuration file support
- [ ] Logging framework integration
- [ ] Performance metrics and monitoring
- [ ] WebSocket compression support
- [ ] Multi-threaded message processing
- [ ] Connection pooling

## 📄 License

This project is created for educational and interview purposes.

## 👤 Author

**Interview Submission** - C++ Developer Position  
Date: November 2025

---

## 🎯 Requirements Checklist

### Core Requirements
- [x] WebSocket client implementation
- [x] Connect to echo servers
- [x] Send text messages
- [x] Receive and display messages
- [x] Command-line interface
- [x] Error handling
- [x] Graceful disconnection
- [x] GN build system
- [x] Debug and release configurations
- [x] Proper build flags

### Bonus Features
- [x] SSL/TLS support (WSS)
- [x] Binary message format
- [x] GCC support
- [x] Clang support

### Testing
- [x] Unit tests for critical components
- [x] Connection tests
- [x] Message sending/receiving tests
- [x] Error handling tests

### Code Quality
- [x] Modular design (separate files)
- [x] Clean code structure
- [x] Proper error handling
- [x] Documentation
- [x] Professional build system

---

**End of README**
