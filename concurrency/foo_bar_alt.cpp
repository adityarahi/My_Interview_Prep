#include <iostream>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <chrono>

class FooBarAlt {
    std::mutex mtx;
    std::condition_variable cv_foo;
    std::condition_variable cv_bar;
    int a{1};

public:
    void printFoo() {
        std::unique_lock<std::mutex> lock(mtx);
        cv_foo.wait(lock, [this] {return (a != 0);});
        std::cout << "foo" << std::endl;
        a ^= 1;
        cv_bar.notify_one();
    }

    void printBar() {
        std::unique_lock<std::mutex> lock(mtx);
        cv_bar.wait(lock, [this] {return (a != 1);});
        std::cout << "bar" << std::endl;
        a ^= 1;
        cv_foo.notify_one();
    }
};

int main() {
    FooBarAlt obj;
    std::thread t_foo([&obj] {
        for(int i = 1; i < 5; i++) {
            obj.printFoo();
        }
    });

    std::thread t_bar([&obj] {
        for(int i = 1; i < 5; i++) {
            obj.printBar();
        }
    });

    t_foo.join();
    t_bar.join();
}