#include <iostream>
#include <mutex>
#include <thread>
#include <chrono>
#include <condition_variable>
#include <queue>

template<typename T>
class BoundedBuffer {
    std::mutex mtx_;
    std::queue<T> q_;
    std::condition_variable notFull_;
    std::condition_variable notEmpty_;
    int capacity_;

public:
    BoundedBuffer(int capacity) : capacity_(capacity) {}

    void produce(T item) {
        std::unique_lock<std::mutex> lock(mtx_);
        notFull_.wait(lock, [this]{ return q_.size() < capacity_ ;});
        q_.push(item);
        notEmpty_.notify_one();
    }

    T consume() {
        std::unique_lock<std::mutex> lock(mtx_);
        notEmpty_.wait(lock, [this] { return q_.size() > 0; });
        T obj = q_.front();
        q_.pop();
        notFull_.notify_one();
        return obj;
    }
};

int main() {
    BoundedBuffer<int> buf(5);
    std::mutex cout_mtx;
    std::thread p1([&buf, &cout_mtx] {
        for(int i = 1; i < 20; i++) {
            buf.produce(i);
            {
                std::lock_guard<std::mutex> lockit(cout_mtx);
                std::cout << "thread p1 produced: " << i << "\n";
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        }
    });
    std::thread p2([&buf, &cout_mtx] {
        for(int i = 1; i < 20; i++) {
            buf.produce(i);
            {
                std::lock_guard<std::mutex> lockit(cout_mtx);
                std::cout << "thread p2 produced: " << i << "\n";
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        }
    });
    std::thread c1([&buf, &cout_mtx] {
        for(int i = 1; i < 20; i++) {
            int x = buf.consume();
            {
                std::lock_guard<std::mutex> lockit(cout_mtx);
                std::cout << "c1 consumed: " << x << "\n";
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        }
    });
    std::thread c2([&buf, &cout_mtx] {
        for(int i = 1; i < 20; i++) {
            int x = buf.consume();
            {
                std::lock_guard<std::mutex> lockit(cout_mtx);
                std::cout << "c2 consumed: " << x << "\n";
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        }
    });

    p1.join();
    p2.join();
    c1.join();
    c2.join();
}
