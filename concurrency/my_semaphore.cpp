#include <iostream>
#include <mutex>
#include <thread>
#include <chrono>
#include <condition_variable>

class Semaphore {
    std::mutex mtx;
    std::condition_variable cv;
    int count{1};

public:
    Semaphore(int initial_count) : count(initial_count) {}

    void wait() { // acquire
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [this] { return count > 0; });
        count--;
    }

    void signal() { // release
        std::lock_guard<std::mutex> lock(mtx);
        count++;
        cv.notify_one();
    }
};

void use_connection(int id, Semaphore& pool) {
    pool.wait();
    std::cout << "Connection acquired by tid: " << std::this_thread::get_id() << ", "
        << " id: " << id << "\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    std::cout << "Releasing Connection: tid: " << std::this_thread::get_id() << "\n";
    pool.signal();
}

int main() {
    Semaphore pool(3);
    std::thread t1(use_connection, 1, std::ref(pool));
    std::thread t2(use_connection, 2, std::ref(pool));
    std::thread t3(use_connection, 3, std::ref(pool));
    std::thread t4(use_connection, 4, std::ref(pool));
    std::thread t5(use_connection, 5, std::ref(pool));
    std::thread t6(use_connection, 6, std::ref(pool));

    t1.join();
    t2.join();
    t3.join();
    t4.join();
    t5.join();
    t6.join();

    return 0;
}