#include <iostream>
#include <thread>
#include <mutex>
#include <vector>

class Node {
public:
    Node(int k, int v) : key(k), val(v) {}
    int key;
    int val;
    Node* next{nullptr};
};

class HashTable {
    std::vector<Node*> buckets;
    std::vector<std::mutex> mutexes_; // non-copyable and non-movable
    int capacity_;
    int hash(int key) { // can have a more complicated hash function
        return key % capacity_;
    }

public:
    HashTable(int capacity) : capacity_(capacity), mutexes_(capacity) {
        buckets.resize(capacity, nullptr);
    }

    void put(int key, int val) {
        int id = hash(key);
        std::lock_guard<std::mutex> lock(mutexes_[id]);
        Node* curr = buckets[id];
        while(curr != nullptr) {
            if(curr->key == key) {
                curr->val = val; return;
            }
            curr = curr->next;
        }
        curr = new Node(key, val);
        curr->next = buckets[id];
        buckets[id] = curr;
    }
    int get(int key) {
        int id = hash(key);
        std::lock_guard<std::mutex> lock(mutexes_[id]);
        Node* curr = buckets[id];
        while(curr != nullptr) {
            if(curr->key == key) {
                return curr->val;
            }
            curr = curr->next;
        }
        return -1;
    }
    int remove(int key) {
        int id = hash(key);
        std::lock_guard<std::mutex> lock(mutexes_[id]);
        Node* prev = buckets[id];
        if(prev == nullptr) return -1;
        if(prev->key == key) {
            int val = prev->val;
            buckets[id] = prev->next;
            prev->next = nullptr;
            delete prev;
            return val;
        }
        Node* curr = prev->next;
        while(curr != nullptr) {
            if(curr->key == key) {
                prev->next = curr->next;
                curr->next = nullptr;
                int val = curr->val;
                delete curr;
                return val;
            }
            prev = curr;
            curr = curr->next;
        }
        return -1;
    }
};

int main() {
    HashTable hash_obj(7);
    for(int i = 1; i <= 16; i++) {
        hash_obj.put(i, i*100);
    }
    hash_obj.remove(9);
    hash_obj.remove(6);
    for(int i = 1; i <= 16; i++) {
        hash_obj.put(i+77, i*100);
    }
    for(int i = 1; i <= 16; i++) {
        std::cout << i << " : key, val: " << hash_obj.get(i) << "\n";
    }

    std::thread t1([&hash_obj] {
        for(int i = 1; i <= 16; i++) {
            hash_obj.put(i, i*100);
        }
        for(int i = 1; i <= 16; i++) {
            std::cout << i << " : key, val: " << hash_obj.get(i) << "\n";
        }
    });

    std::thread t2([&hash_obj] {
        for(int i = 1; i <= 16; i++) {
            hash_obj.put(i, i*100);
        }
        for(int i = 1; i <= 16; i++) {
            std::cout << i << " : key, val: " << hash_obj.get(i) << "\n";
        }
    });
}