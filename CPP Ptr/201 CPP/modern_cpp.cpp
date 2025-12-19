#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Resource {
public:
    Resource() = default;
    ~Resource() = default;
    
    Resource(const Resource&) = delete;
    Resource& operator=(const Resource&) = delete;
    
    Resource(Resource&&) = default;
    Resource& operator=(Resource&&) = default;
};

class DataHolder {
    std::string data;
public:
    DataHolder(std::string s) : data(std::move(s)) {}
    ~DataHolder() = default;
    
    DataHolder(const DataHolder&) = delete;
    DataHolder& operator=(const DataHolder&) = delete;
    
    DataHolder(DataHolder&&) = default;
    DataHolder& operator=(DataHolder&&) = default;
    
    std::string getData() { return data; }
};

class SimpleClass {
public:
    SimpleClass() = default;
    ~SimpleClass() = default;
};

class NonCopyable {
public:
    NonCopyable() = default;
    
    NonCopyable(const NonCopyable&) = delete;
    NonCopyable& operator=(const NonCopyable&) = delete;
};

class Container {
    std::vector<int> items;
public:
    Container() = default;
    
    Container(const Container&) = default;
    Container& operator=(const Container&) = default;
    
    Container(Container&&) = default;
    Container& operator=(Container&&) = default;
    
    void add(int x) { items.push_back(x); }
    size_t size() { return items.size(); }
};

int main() {
    DataHolder d1("hello");
    DataHolder d2 = std::move(d1);
    
    Container c1;
    c1.add(10);
    Container c2 = std::move(c1);
    
    std::cout << d2.getData() << std::endl;
    std::cout << c2.size() << std::endl;
    
    return 0;
}
