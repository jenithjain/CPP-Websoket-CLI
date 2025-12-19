#include <iostream>
#include <functional>
#include <string>

void DoNothing() {}

class Example {
    int value;
    std::string name;
    int* ptr;
    
public:
    Example(int v, std::string n) : value(v), name(n), ptr(new int(42)) {}
    ~Example() { delete ptr; }
    
    int getValue() const { return value; }
    std::string getName() const { return name; }
    bool isEmpty() const { return name.empty(); }
    int getSize() const { return name.size(); }
    int getDouble() const { return value * 2; }
    
    int* getPtr() const { return ptr; }
    const std::string* getNamePtr() const { return &name; }
    
    void process(std::function<void(int)> callback) {
        callback(value);
    }
};

class Calculator {
    static constexpr int MAX_VALUE = 100;
    static constexpr double PI = 3.14159;
    static constexpr int DEFAULT_SIZE = 10;
    static constexpr bool DEBUG_MODE = false;
    static constexpr char SEPARATOR = ',';
    
public:
    void run() {
        std::cout << "Max: " << MAX_VALUE << std::endl;
        std::cout << "Pi: " << PI << std::endl;
    }
};

int main() {
    Example ex(42, "test");
    
    std::cout << ex.getValue() << std::endl;
    std::cout << ex.getName() << std::endl;
    
    ex.process([](int x) {
        std::cout << "Lambda: " << x << std::endl;
    });
    
    auto doWork = [](int x) { return x * 2; };
    std::cout << doWork(10) << std::endl;
    
    auto noop = []() {};
    noop();
    
    DoNothing();
    
    Calculator calc;
    calc.run();
    
    return 0;
}
#include <iostream>
#include <functional>
#include <string>

void DoNothing() {}

class Example {
    int value;
    std::string name;
    int* ptr;
    
public:
    Example(int v, std::string n) : value(v), name(n), ptr(new int(42)) {}
    ~Example() { delete ptr; }
    
    int getValue() const { return value; }
    std::string getName() const { return name; }
    bool isEmpty() const { return name.empty(); }
    int getSize() const { return name.size(); }
    int getDouble() const { return value * 2; }
    
    int* getPtr() const { return ptr; }
    const std::string* getNamePtr() const { return &name; }
    
    void process(std::function<void(int)> callback) {
        callback(value);
    }
};

class Calculator {
    static constexpr int MAX_VALUE = 100;
    static constexpr double PI = 3.14159;
    static constexpr int DEFAULT_SIZE = 10;
    static constexpr bool DEBUG_MODE = false;
    static constexpr char SEPARATOR = ',';
    
public:
    void run() {
        std::cout << "Max: " << MAX_VALUE << std::endl;
        std::cout << "Pi: " << PI << std::endl;
    }
};

int main() {
    Example ex(42, "test");
    
    std::cout << ex.getValue() << std::endl;
    std::cout << ex.getName() << std::endl;
    
    ex.process([](int x) {
        std::cout << "Lambda: " << x << std::endl;
    });
    
    auto doWork = [](int x) { return x * 2; };
    std::cout << doWork(10) << std::endl;
    
    auto noop = []() {};
    noop();
    
    DoNothing();
    
    Calculator calc;
    calc.run();
    
    return 0;
}


// void doNothing() {
// }

// class Example {
// private:
//     int value;
//     string name;

// public:
//     Example(int v, string n) {
//         value = v;
//         name = n;
//     }

//     int getValue() {
//         return value;
//     }

//     string getName() {
//         return name;
//     }

//     bool isNameEmpty() {
//         return name.empty();
//     }

//     int getNameLength() {
//         return name.length();
//     }

//     int getDoubleValue() {
//         return value * 2;
//     }

//     void printValue() {
//         cout << "Value is: " << value << endl;
//     }
// };

// class Calculator {
// private:
//     const int MAX_VALUE = 100;
//     const double PI = 3.14;

// public:
//     void showConstants() {
//         cout << "Max Value: " << MAX_VALUE << endl;
//         cout << "PI: " << PI << endl;
//     }
// };

// int main() {
//     Example ex(42, "Test");

//     cout << ex.getValue() << endl;
//     cout << ex.getName() << endl;

//     ex.printValue();

//     cout << "Double Value: " << ex.getDoubleValue() << endl;
//     cout << "Name Length: " << ex.getNameLength() << endl;

//     doNothing();

//     Calculator calc;
//     calc.showConstants();

//     return 0;
// }
