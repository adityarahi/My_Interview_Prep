#include <iostream>
#include <fstream>
#include <mutex>
#include <thread>
#include <chrono>
#include <string>
#include <sstream>

enum class LogLevels {
    DEBUG,
    INFO,
    WARNING,
    ERROR
};

std::string toString(const LogLevels& level) {
    switch(level) {
        case LogLevels::DEBUG: return "DEBUG";
        case LogLevels::INFO: return "INFO";
        case LogLevels::WARNING: return "WARNING";
        case LogLevels::ERROR: return "ERROR";
    }
    return "";
} 

class Logger {
    Logger() {}
    Logger(const std::string& filename) {
        outFile.open(filename);
    }
    ~Logger() {
        outFile.close();
    }
    static Logger* instance_;

    // protects the static instance_ pointer, exists at class level, before any Logger object is created
    static std::mutex mtx_; 
    std::ofstream outFile;

    // protects outFile, instance-level state, lives inside the object when the object is created
    std::mutex log_mtx_; 

public:
    Logger(Logger& obj) = delete;
    void operator=(const Logger&) = delete;
    static Logger* getInstance(const std::string& filename) {
        std::lock_guard<std::mutex> lock(mtx_);
        if(instance_ == nullptr) {
            instance_ = new Logger(filename);
        }
        return instance_;
    }

    void log(const LogLevels& level, const std::string& message) {
        std::lock_guard<std::mutex> lock(log_mtx_);
        if(outFile.is_open()) {
            outFile << "[" << toString(level) << "]:" << message << std::endl; 
        }
        if(level == LogLevels::WARNING || level == LogLevels::ERROR) {
            std::cout << "[" << toString(level) << "]:" << message << std::endl; 
        }
    } 
};

// Static methods should be defined outside the class
Logger* Logger::instance_ = nullptr;
std::mutex Logger::mtx_;

int main() {
    Logger* logger = Logger::getInstance("file_info_logs.txt");
    std::thread t1([logger]{
        std::ostringstream oss;
        oss << std::this_thread::get_id();
        logger->log(LogLevels::WARNING, "Testing to see if warning message works: " + oss.str());
        logger->log(LogLevels::INFO, "Testing to see if info message works: " + oss.str());
    });

    std::thread t2([logger]{
        std::ostringstream oss;
        oss << std::this_thread::get_id();
        logger->log(LogLevels::ERROR, "Testing to see if error message works: " + oss.str());
        logger->log(LogLevels::DEBUG, "Testing to see if debug message works: " + oss.str());
    });

    t1.join();
    t2.join();
}