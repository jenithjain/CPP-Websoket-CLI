#include <iostream>
#include <memory>
#include <functional>
#include <string>

class MyObject : public std::enable_shared_from_this<MyObject> {
private:
    std::string name_;
    int value_;

public:
    MyObject(const std::string& name, int value) 
        : name_(name), value_(value) {
        std::cout << "MyObject '" << name_ << "' created\n";
    }

    ~MyObject() {
        std::cout << "MyObject '" << name_ << "' destroyed\n";
    }

    void DoSomething(int param) {
        std::cout << "MyObject::DoSomething called on '" << name_ 
                  << "' with param=" << param 
                  << ", value=" << value_ << "\n";
        value_ += param;
    }

    // This method creates a "bound callback" similar to Chromium's BindOnce
    // It captures a weak_ptr to 'this', making the callback safe to call even after deletion
    std::function<void(int)> CreateCallback() {
        // Get a weak_ptr to this object
        std::weak_ptr<MyObject> weak_this = weak_from_this();

        // Return a lambda that captures the weak_ptr
        // This is the equivalent of Chromium's: BindOnce(&MyObject::DoSomething, weak_ptr_factory_.GetWeakPtr())
        return [weak_this](int param) {
            // Try to lock the weak_ptr to get a shared_ptr
            // This will return nullptr if the object has been deleted
            if (auto shared_this = weak_this.lock()) {
                std::cout << "[Callback executing - object is alive]\n";
                shared_this->DoSomething(param);
            } else {
                std::cout << "[Callback skipped - object was deleted (safe!)]\n";
            }
        };
    }
};

// Helper function to simulate posting a task/callback
void SimulateAsyncTask(std::function<void(int)> callback, int delay_indicator) {
    std::cout << "\n--- Simulating async task (delay=" << delay_indicator << ") ---\n";
    callback(delay_indicator);
}

int main() {
    std::cout << "=== Chromium WeakPtr + BindOnce Equivalent Demo ===\n\n";

    // SCENARIO 1: Object alive when callback runs (SAFE)
    std::cout << "SCENARIO 1: Object exists when callback runs\n";
    std::cout << "--------------------------------------------\n";
    {
        auto obj1 = std::make_shared<MyObject>("Object1", 100);
        auto callback1 = obj1->CreateCallback();
        
        SimulateAsyncTask(callback1, 1);
        // obj1 is still alive here
    }

    std::cout << "\n\n";

    // SCENARIO 2: Object deleted before callback runs (SAFE - no crash!)
    std::cout << "SCENARIO 2: Object deleted before callback runs\n";
    std::cout << "------------------------------------------------\n";
    std::function<void(int)> callback2;
    {
        auto obj2 = std::make_shared<MyObject>("Object2", 200);
        callback2 = obj2->CreateCallback();
        std::cout << "Callback created, now deleting object...\n";
        // obj2 goes out of scope and is deleted here
    }
    
    std::cout << "\nNow attempting to run callback after object deletion:\n";
    SimulateAsyncTask(callback2, 2);  // Object is gone, but callback is SAFE!

    std::cout << "\n\n";

    // SCENARIO 3: Multiple callbacks, object deleted between them
    std::cout << "SCENARIO 3: Multiple callbacks with early deletion\n";
    std::cout << "---------------------------------------------------\n";
    std::function<void(int)> callback3a;
    std::function<void(int)> callback3b;
    
    {
        auto obj3 = std::make_shared<MyObject>("Object3", 300);
        callback3a = obj3->CreateCallback();
        callback3b = obj3->CreateCallback();
        
        SimulateAsyncTask(callback3a, 1);  // Object alive
        
        std::cout << "\nDeleting object now...\n";
       
    }
    
    SimulateAsyncTask(callback3b, 2);  // Object deleted - callback safely skips

    std::cout << "\n=== Demo Complete ===\n";
    std::cout << "\nKEY TAKEAWAYS:\n";
    std::cout << "1. std::weak_ptr allows checking if object still exists\n";
    std::cout << "2. Callbacks capture weak_ptr, not raw pointers or shared_ptr\n";
    std::cout << "3. weak_ptr.lock() returns nullptr if object deleted - safe!\n";
    std::cout << "4. This prevents use-after-free bugs in async code\n";
    std::cout << "5. Chromium's WeakPtr works exactly like this pattern\n";

    return 0;
}

