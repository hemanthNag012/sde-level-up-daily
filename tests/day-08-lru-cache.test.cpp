#include "../solutions/day-08-lru-cache.cpp"
#include <cassert>

// Optional hand-rolled list shown in the write-up; tested so the page stays correct.
class LRUCacheByHand {
    struct Node { int key, value; Node *prev, *next; };
    int capacity;
    Node head{0, 0, nullptr, nullptr}, tail{0, 0, nullptr, nullptr};   // sentinels
    unordered_map<int, Node*> where;

    void unlink(Node* n) { n->prev->next = n->next; n->next->prev = n->prev; }
    void pushFront(Node* n) {
        n->prev = &head; n->next = head.next;
        head.next->prev = n; head.next = n;
    }

public:
    LRUCacheByHand(int capacity) : capacity(capacity) { head.next = &tail; tail.prev = &head; }
    ~LRUCacheByHand() { for (auto& entry : where) delete entry.second; }
    LRUCacheByHand(const LRUCacheByHand&) = delete;
    LRUCacheByHand& operator=(const LRUCacheByHand&) = delete;

    int get(int key) {
        auto it = where.find(key);
        if (it == where.end()) return -1;
        unlink(it->second); pushFront(it->second);
        return it->second->value;
    }

    void put(int key, int value) {
        auto it = where.find(key);
        if (it != where.end()) {
            it->second->value = value;
            unlink(it->second); pushFront(it->second);
            return;
        }
        if (capacity <= 0) return;
        if ((int)where.size() == capacity) {
            Node* old = tail.prev;
            unlink(old); where.erase(old->key); delete old;
        }
        Node* n = new Node{key, value, nullptr, nullptr};
        pushFront(n); where[key] = n;
    }
};

template <class Cache>
void scenarios() {
    Cache c(2);
    c.put(1, 1); c.put(2, 2);
    assert(c.get(1) == 1);
    c.put(3, 3);                      // evicts 2, because 1 was just read
    assert(c.get(2) == -1);
    c.put(4, 4);                      // evicts 1
    assert(c.get(1) == -1);
    assert(c.get(3) == 3);
    assert(c.get(4) == 4);

    Cache update(2);
    update.put(1, 1); update.put(2, 2);
    update.put(1, 10);                // updating also refreshes recency and evicts nothing
    update.put(3, 3);                 // so 2 goes
    assert(update.get(1) == 10 && update.get(2) == -1 && update.get(3) == 3);

    Cache one(1);
    one.put(1, 1); one.put(2, 2);
    assert(one.get(1) == -1 && one.get(2) == 2);

    Cache zero(0);
    zero.put(1, 1);
    assert(zero.get(1) == -1);
}

int main() {
    scenarios<LRUCache>();
    scenarios<LRUCacheByHand>();
}
