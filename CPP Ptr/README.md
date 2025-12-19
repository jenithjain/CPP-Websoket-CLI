# C++ Learning Projects

Collection of C++ examples demonstrating modern C++ features and patterns used in Chromium.

## Projects

### WeakPtr Examples
**weakptr_demo.cpp** - Simple demonstration of weak_ptr pattern
- Shows how callbacks can safely outlive objects
- Prevents use-after-free bugs
- Mirrors Chromium's WeakPtr behavior

**weak_ptr_callback_example.cpp** - Extended WeakPtr examples
- Multiple scenarios with object lifetime
- Async callback safety patterns
- Detailed explanations

### Modern C++ Features
**modern_cpp.cpp** - Modern C++ member functions
- `= delete` (DISALLOW_COPY_AND_ASSIGN)
- `= default` for constructors/destructors
- Move semantics with `&&`
- Non-copyable and movable classes

### 201 CPP Series

**201 CPP/const_lambda.cpp** - Const correctness and lambdas
- Const accessor methods
- Lambda functions replacing helper functions
- constexpr constants
- Const-correct pointer returns

**201 part3/part3.cpp** - Advanced patterns
- Pass by value vs const reference
- Smart pointers (make_shared)
- RAII scoping objects
- std::variant usage
- STL algorithms (sort, find, accumulate, transform)

## Compilation

All files can be compiled with g++:

```powershell
g++ filename.cpp -o filename
.\filename.exe
```

Or combined:
```powershell
g++ filename.cpp -o filename ; if ($?) { .\filename.exe }
```

## Key Concepts Covered

- **Smart Pointers**: shared_ptr, weak_ptr, make_shared
- **Move Semantics**: Rvalue references, std::move
- **Lambda Functions**: Capturing, inline callbacks
- **Const Correctness**: Const methods, const pointers
- **RAII**: Resource management through scoping
- **STL Algorithms**: Modern C++ standard library usage
- **Type Safety**: std::variant, constexpr

## Learning Goals

Understanding patterns used in large codebases like Chromium:
- Memory safety without garbage collection
- Preventing use-after-free bugs
- Efficient object transfers with move semantics
- Clear ownership semantics with smart pointers
