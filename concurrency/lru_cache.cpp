#include <iostream>
#include <vector>
#include <unordered_map>
#include <mutex>

class Node {
public:
    Node(int k, int v) : key(k), val(v) {} 
    Node* prev{nullptr};
    Node* next{nullptr};
    int key;
    int val;
};

class LRUCache {
    int size_;
    Node* head;
    Node* tail;
    std::unordered_map<int, Node*> mp;
    std::mutex mtx_;

public:
    LRUCache(int capacity) : size_(capacity) {
        head = new Node(-1, 0);
        tail = new Node(-2, 0);
        head->next = tail;
        tail->prev = head;
    }

    ~LRUCache() {
        Node* prev = head;
        Node* curr = head->next;
        delete prev;
        while(curr != nullptr) {
            prev = curr;
            curr = curr->next;
            delete prev;
        }
    }

    int get(int key) {
        std::lock_guard<std::mutex> lock(mtx_);
        if(mp.find(key) == mp.end()) return -1;
        Node* curr = mp[key];
        deleteNode(curr);
        insertNode(curr);
        return curr->val;
    }

    void put(int key, int val) {
        std::lock_guard<std::mutex> lock(mtx_);
        Node* curr = nullptr;
        if(mp.find(key) == mp.end()) {
            curr = new Node(key, val);
        }
        else {
            curr = mp[key];
            deleteNode(curr);
            delete curr;
            curr = new Node(key, val);
        }
        mp[key] = curr;
        insertNode(curr);
        if(mp.size() > size_) {
            Node* curr = tail->prev;
            mp.erase(curr->key);
            deleteNode(curr);
            delete curr;
        }
    }

    void insertNode(Node* node) {
        Node* curr = head->next;
        head->next = node;
        node->prev = head;
        node->next = curr;
        curr->prev = node;
    }

    void deleteNode(Node* node) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        node->next = nullptr;
        node->prev = nullptr;
    }
};

int main() {
    LRUCache cache(5);
    cache.put(3,10);
    cache.put(7,9);
    std::cout << cache.get(7) << ": key 7\n";
    cache.put(8,19);
    cache.put(7,6);
    std::cout << cache.get(7) << ": key 7\n";
    cache.put(3,27);
    std::cout << cache.get(2) << ": key 2\n";
    cache.put(1,4);
    cache.put(4,36);
    cache.put(13,20);
    std::cout << cache.get(1) << ": key 1\n";
}

