#include <iostream>
#include <memory>
#include <functional>


class Worker : public std::enable_shared_from_this<Worker> {
public:
    void DoWork() {
        std::cout << "Doing work\n";
    }

    std::function<void()> CreateCallback() {
        std::weak_ptr<Worker> weak = weak_from_this();

        return [weak]() {
            if (auto strong = weak.lock()) {
                strong->DoWork();
            } else {
                std::cout << "Worker already deleted, callback skipped\n";
            }
        };
    }
};

int main() {
    std::shared_ptr<Worker> w = std::make_shared<Worker>();

    auto cb = w->CreateCallback();

    std::cout << "Deleting Worker\n";
    w.reset(); 

    std::cout << "Running callback\n";
    cb();        

    return 0;
}
