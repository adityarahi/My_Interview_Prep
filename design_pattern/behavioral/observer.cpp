#include <iostream>
#include <string>
#include <memory>
#include <map>
#include <list>
#include <shared_mutex>
#include <thread>

enum class EventType {
    LOG = 1,
    EMAIL = 2
};

class EventListener {
public:
    virtual ~EventListener() {}
    virtual void update(const std::string& filename) = 0;
};

class LoggingListener: public EventListener {
public:
    void update(const std::string& log_filename) override {
        std::cout << "LOGGER:: Updates made to file: " << log_filename << "\n";
    }
};

class EmailListener: public EventListener {
public:
    void update(const std::string& filename) override {
        std::cout << "EMAIL:: Updates made to file: " << filename << "\n";
    }
};

class EventManager {
private:
    std::map<EventType, std::list<std::shared_ptr<EventListener>>> listeners;
    mutable std::shared_mutex mtx_;

public:
    void subscribe(EventType etype, std::shared_ptr<EventListener> listener) {
        std::unique_lock<std::shared_mutex> lock(mtx_);
        listeners[etype].push_back(listener);
    }

    void unsubscribe(EventType etype, std::shared_ptr<EventListener> listener) {
        std::unique_lock<std::shared_mutex> lock(mtx_);
        listeners[etype].remove(listener);
    }

    void notify(EventType etype, const std::string& data) {
        std::shared_lock<std::shared_mutex> lock(mtx_);
        for(const auto& listener: listeners[etype]) {
            listener->update(data);
        }
    }
};

class Editor {
private:
    std::unique_ptr<EventManager> events;

public:
    Editor() {
        events = std::make_unique<EventManager>();
    }

    EventManager* getEventManager() { return events.get(); }

    void openFile() {
        std::cout << "File opened\n";
        events->notify(EventType::LOG, "just_a_file.txt");
    }

    void saveFile() {
        std::cout << "File saved\n";
        events->notify(EventType::LOG, "just_a_file.txt");
        events->notify(EventType::EMAIL, "just_a_file.txt");
    }
};

int main() {
    Editor editor;
    EventManager* mgr = editor.getEventManager();

    auto logger = std::make_shared<LoggingListener>();
    auto emailer = std::make_shared<EmailListener>();

    mgr->subscribe(EventType::LOG, logger);
    mgr->subscribe(EventType::EMAIL, emailer);

    // concurrent notifications from multiple threads
    std::thread t1([&editor] { editor.openFile(); });
    std::thread t2([&editor] { editor.saveFile(); });
    std::thread t3([&editor] { editor.saveFile(); });

    t1.join();
    t2.join();
    t3.join();

    mgr->unsubscribe(EventType::EMAIL, emailer);
    editor.saveFile();  // email listener no longer notified
}
