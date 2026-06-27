#include <iostream>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <chrono>
#include <vector>
#include <queue>
#include <functional>

class ThreadPool {

    int num_threads_;
    std::vector<std::thread> workers_;
    std::queue<std::function<void()>> task_queue_;
    std::mutex mtx_;
    std::condition_variable cv_;
    bool stopped{false};

public:
    ThreadPool(int num_threads) : num_threads_(num_threads) {
        for(int i = 0; i < num_threads; i++) {
            workers_.emplace_back([this] {
                while(true){
                    std::function<void()> task;
                    {
                        std::unique_lock<std::mutex> lock(mtx_);
                        cv_.wait(lock, [this] {return !task_queue_.empty() || stopped;});
                        if(task_queue_.empty() && stopped) return; // shutdown
                        task = task_queue_.front();
                        task_queue_.pop();
                    }
                    task();
                }
            });
        }
    }
    void submit(std::function<void()> task) {
        {
            std::lock_guard<std::mutex> lock(mtx_);
            task_queue_.push(task);
        }
        cv_.notify_one(); // wake one worker thread
    }
    ~ThreadPool() {
        {
            std::lock_guard<std::mutex> lock(mtx_);
            stopped = true;
        }
        cv_.notify_all();
        for(int i = 0; i < workers_.size(); i++) {
            if(workers_[i].joinable())
            workers_[i].join();
        }
    }
};

int main() {
    ThreadPool task_manager(4);
    std::mutex cout_mtx;
    for(int i = 1; i <= 10; i++) {
        task_manager.submit([i, &cout_mtx]() {
            {
                std::lock_guard<std::mutex> lock(cout_mtx);
                std::cout << "Task " << i << " is on running thread: " << std::this_thread::get_id() << "\n";
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        });
    }
}   