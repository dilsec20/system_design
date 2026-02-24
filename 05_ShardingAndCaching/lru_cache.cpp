#include <iostream>
#include <unordered_map>
#include <list>
#include <string>

using namespace std;

class LRUCache {
private:
    int capacity;
    
    // The Doubly Linked List stores the keys. 
    // Front = Most Recently Used, Back = Least Recently Used
    list<string> lru_list; 
    
    // Hash map stores Key -> {Value, Iterator to node in linked list}
    // This gives us O(1) lookup AND O(1) list node removal
    unordered_map<string, pair<string, list<string>::iterator>> cache;

public:
    LRUCache(int cap) : capacity(cap) {}

    string get(const string& key) {
        if (cache.find(key) == cache.end()) {
            cout << "[Cache Miss] Key: " << key << " not found.\n";
            return "NOT_FOUND";
        }

        // Cache Hit! We must now mark it as Most Recently Used.
        // 1. Erase it from its current position in the list
        lru_list.erase(cache[key].second);
        // 2. Push it to the front of the list
        lru_list.push_front(key);
        // 3. Update the iterator in the hash map
        cache[key].second = lru_list.begin();

        cout << "[Cache Hit] Key: " << key << " -> " << cache[key].first << "\n";
        return cache[key].first;
    }

    void put(const string& key, const string& value) {
        // If key already exists, simply update value and make it MRU
        if (cache.find(key) != cache.end()) {
            cache[key].first = value;
            get(key); // Re-use get logic to bump it to the front
            return;
        }

        // Key doesn't exist. Before adding, check capacity.
        if (cache.size() >= capacity) {
            // Evict Least Recently Used (the one at the back of the list)
            string lru_key = lru_list.back();
            lru_list.pop_back();
            cache.erase(lru_key);
            cout << "[Eviction] Cache full. Evicted LRU key: " << lru_key << "\n";
        }

        // Insert new key-value pair as Most Recently Used
        lru_list.push_front(key);
        cache[key] = {value, lru_list.begin()};
        cout << "[Saved] Key: " << key << " -> " << value << "\n";
    }
};

int main() {
    LRUCache lru(3); // Cache capacity is 3

    cout << "--- Populating Cache ---\n";
    lru.put("user:1", "Alice Data");
    lru.put("user:2", "Bob Data");
    lru.put("user:3", "Charlie Data");

    cout << "\n--- Reading Data (makes it recently used) ---\n";
    lru.get("user:1"); 

    cout << "\n--- Adding 4th item (should evict user:2, NOT user:1) ---\n";
    lru.put("user:4", "David Data"); // Capacity is 3, must evict.

    cout << "\n--- Verifying Eviction ---\n";
    lru.get("user:2"); // Should be a MISS
    lru.get("user:1"); // Should be a HIT

    return 0;
}
