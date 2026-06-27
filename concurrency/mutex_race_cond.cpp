#include <iostream>
#include <mutex>
#include <thread>

class UnsafeCounter {
    int cnt{0};
public:
    void increment() { 
        for(int i = 0; i < 1000000; i++) cnt++; // race condition: two threads write cnt simultaneously
    }
    int get_count() { return cnt;}
};

class SafeCounter {
    int cnt{0};
    std::mutex mtx;
public:
    void increment() {
        std::lock_guard<std::mutex> lock(mtx);
        for(int i = 0; i < 1000000; i++) {
            cnt++;
        }
    }
    int get_count() {
        std::lock_guard<std::mutex> lock(mtx);
        return cnt;
    }
};

int main() {
    UnsafeCounter ctr1;
    std::thread t1(&UnsafeCounter::increment, &ctr1);
    std::thread t2(&UnsafeCounter::increment, &ctr1);
    t1.join();
    t2.join();
    std::cout << "value of unsafe counter is: " << ctr1.get_count() << "\n";

    SafeCounter ctr2;
    std::thread t3(&SafeCounter::increment, &ctr2);
    std::thread t4(&SafeCounter::increment, &ctr2);
    t3.join();
    t4.join();
    std::cout << "value of safe counter is: " << ctr2.get_count() << "\n";
}