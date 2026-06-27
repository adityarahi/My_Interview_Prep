#include <iostream>
#include <queue>
#include <vector>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <memory>
#include <chrono>
#include <string>

class Connection {
    int id_;
public:
    Connection(int id) : id_(id) {}
    int getId() const { return id_; }
    void query(const std::string& sql) {
        std::cout << "[Connection " << id_ << "] executing: " << sql << "\n";
    }
};

// Forward declaration needed for ConnectionGuard
class ConnectionPool;

// RAII wrapper — releases connection automatically when destroyed
class ConnectionGuard {
    Connection* conn_;
    ConnectionPool& pool_;
public:
    ConnectionGuard(Connection* conn, ConnectionPool& pool)
        : conn_(conn), pool_(pool) {}
    ~ConnectionGuard();                        // defined after ConnectionPool
    ConnectionGuard(const ConnectionGuard&) = delete;
    ConnectionGuard& operator=(const ConnectionGuard&) = delete;
    Connection* operator->() { return conn_; } // use like a pointer
    Connection* get()         { return conn_; }
};

class ConnectionPool {
    std::vector<std::unique_ptr<Connection>> all_;  // owns all connections
    std::queue<Connection*>                  pool_; // available connections
    std::mutex                               mtx_;
    std::condition_variable                  cv_;

public:
    ConnectionPool(int size) {
        for(int i = 1; i <= size; i++) {
            all_.push_back(std::make_unique<Connection>(i));
            pool_.push(all_.back().get());
        }
    }

    // Blocks until a connection is available
    Connection* acquire() {
        std::unique_lock<std::mutex> lock(mtx_);
        cv_.wait(lock, [this] { return !pool_.empty(); });
        Connection* conn = pool_.front();
        pool_.pop();
        std::cout << "[Pool] Acquired connection " << conn->getId()
                  << "  (available: " << pool_.size() << ")\n";
        return conn;
    }

    void release(Connection* conn) {
        {
            std::lock_guard<std::mutex> lock(mtx_);
            pool_.push(conn);
            std::cout << "[Pool] Released connection " << conn->getId()
                      << "  (available: " << pool_.size() << ")\n";
        }
        cv_.notify_one();
    }

    // Convenience: returns RAII guard — no manual release needed
    ConnectionGuard acquireGuard() {
        return ConnectionGuard(acquire(), *this);
    }
};

// Defined here because it needs ConnectionPool to be complete
ConnectionGuard::~ConnectionGuard() {
    pool_.release(conn_);
}

void workerTask(ConnectionPool& pool, int worker_id) {
    // Guard automatically releases connection when function returns
    auto guard = pool.acquireGuard();
    guard->query("SELECT * FROM orders WHERE worker = " + std::to_string(worker_id));
    std::this_thread::sleep_for(std::chrono::milliseconds(300)); // simulate work
}

int main() {
    ConnectionPool pool(3);  // only 3 connections, but 6 threads compete

    std::vector<std::thread> workers;
    for(int i = 1; i <= 6; i++) {
        workers.emplace_back(workerTask, std::ref(pool), i);
    }
    for(auto& w : workers) w.join();
}
