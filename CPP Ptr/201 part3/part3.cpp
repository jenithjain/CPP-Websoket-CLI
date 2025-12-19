#include <iostream>
#include <algorithm>
#include <vector>
#include <map>
#include <memory>
#include <variant>
#include <string>
#include <numeric>
#include<bits/stdc++.h>

void oldWay(const std::string& s) {
    std::cout << s << std::endl;
}

void newWay(std::string s) {
    std::cout << s << std::endl;
}

void process(int x) { std::cout << x << std::endl; }
void calculate(bool flag) { std::cout << flag << std::endl; }
void display(char c) { std::cout << c << std::endl; }
void update(double d) { std::cout << d << std::endl; }
void modify(float f) { std::cout << f << std::endl; }

class Resource {
public:
    Resource() { std::cout << "Resource created\n"; }
    ~Resource() { std::cout << "Resource destroyed\n"; }
};

class Counter {
    int count;
public:
    Counter() : count(0) {}
    void increment() { count++; }
    int get() const { return count; }
};

using RefCounter = std::shared_ptr<Counter>;

RefCounter makeCounter() {
    return std::make_shared<Counter>();
}

class Lock {
public:
    Lock() { std::cout << "Locked\n"; }
    ~Lock() { std::cout << "Unlocked\n"; }
};

class Data {
    std::variant<int, std::string, double> value;
    
public:
    void setInt(int x) { value = x; }
    void setString(std::string s) { value = s; }
    void setDouble(double d) { value = d; }
    
    void print() {
        std::visit([](auto&& arg) {
            std::cout << arg << std::endl;
        }, value);
    }
};

int main() {
    newWay("test");
    
    process(10);
    calculate(true);
    display('A');
    update(3.14);
    modify(2.5f);
    
    auto counter1 = makeCounter();
    auto counter2 = makeCounter();
    counter1->increment();
    std::cout << counter1->get() << std::endl;
    
    {
        Lock lock;
        std::cout << "Working...\n";
    }
    
    {
        Resource res;
        std::cout << "Using resource\n";
    }
    
    std::map<int, std::string> map1 = {{1, "one"}, {2, "two"}};
    std::map<std::string, int> map2 = {{"a", 1}, {"b", 2}};
    
    Data d;
    d.setInt(42);
    d.print();
    d.setString("hello");
    d.print();
    
    std::vector<int> nums = {5, 2, 8, 1, 9};
    
    std::sort(nums.begin(), nums.end());
    
    auto it = std::find(nums.begin(), nums.end(), 8);
    if (it != nums.end()) {
        std::cout << "Found: " << *it << std::endl;
    }
    
    int sum = std::accumulate(nums.begin(), nums.end(), 0);
    std::cout << "Sum: " << sum << std::endl;
    
    std::for_each(nums.begin(), nums.end(), [](int n) {
        std::cout << n << " ";
    });
    std::cout << std::endl;
    
    std::vector<int> doubled(nums.size());
    std::transform(nums.begin(), nums.end(), doubled.begin(), [](int n) {
        return n * 2;
    });
    
    return 0;
}
