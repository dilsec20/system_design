#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <functional>

using namespace std;

// This is a simple hash function adapter using std::hash
unsigned int simple_hash(const string& key) {
    return hash<string>{}(key);
}

class ConsistentHashing {
private:
    // The "Ring". We use std::map because it automatically sorts elements by Key.
    // The Key is the hashed position on the ring. The Value is the Node IP.
    map<unsigned int, string> ring;
    int virtual_nodes_per_physical_node;

public:
    ConsistentHashing(int vnodes = 100) : virtual_nodes_per_physical_node(vnodes) {}

    // Add a physical node (e.g., Redis Cache Server)
    void add_node(const string& node_ip) {
        // We create hundreds of virtual nodes for each physical node
        for (int i = 0; i < virtual_nodes_per_physical_node; ++i) {
            // Suffix the IP to create unique virtual nodes (e.g., 192.168.1.5#0, 192.168.1.5#1)
            string virtual_node_id = node_ip + "#" + to_string(i);
            
            // Hash the virtual node ID and place it on the ring
            unsigned int ring_position = simple_hash(virtual_node_id);
            ring[ring_position] = node_ip;
        }
        cout << "[System] Node " << node_ip << " added. Total physical nodes: " 
             << (ring.size() / virtual_nodes_per_physical_node) << "\n";
    }

    // Remove a physical node (e.g., server crash)
    void remove_node(const string& node_ip) {
        for (int i = 0; i < virtual_nodes_per_physical_node; ++i) {
            string virtual_node_id = node_ip + "#" + to_string(i);
            unsigned int ring_position = simple_hash(virtual_node_id);
            ring.erase(ring_position);
        }
        cout << "[System] Node " << node_ip << " removed via crash/maintenance.\n";
    }

    // Find which node is responsible for storing/retrieving a piece of data
    string get_node(const string& data_key) {
        if (ring.empty()) return "NO_SERVERS_AVAILABLE";

        unsigned int hashed_key = simple_hash(data_key);

        // Find the first node AFTER or AT this hashed key's position on the ring
        // (Walking clockwise around the ring)
        auto it = ring.lower_bound(hashed_key);

        // If the iterator points to the end, it means the key hashed to a value
        // higher than the highest node. It must wrap around to the first node on the ring!
        if (it == ring.end()) {
            it = ring.begin();
        }

        return it->second;
    }
};

int main() {
    // Instantiate with 5 virtual nodes (low number just to make debug output easier to trace; 
    // prod usually uses 100-250)
    ConsistentHashing ch(5); 

    ch.add_node("REDIS-SERVER-A (10.0.0.1)");
    ch.add_node("REDIS-SERVER-B (10.0.0.2)");
    ch.add_node("REDIS-SERVER-C (10.0.0.3)");

    cout << "\n--- Initial Routing of 5 Users ---\n";
    vector<string> users = {"User_Alice", "User_Bob", "User_Charlie", "User_Dave", "User_Eve"};
    
    for (const string& user : users) {
        cout << user << " maps to -> " << ch.get_node(user) << "\n";
    }

    cout << "\n--- Simulated Crash! Server B goes down ---\n";
    ch.remove_node("REDIS-SERVER-B (10.0.0.2)");

    cout << "\n--- Re-Routing Users (Notice Alice & Bob didn't move!) ---\n";
    for (const string& user : users) {
        cout << user << " NOW maps to -> " << ch.get_node(user) << "\n";
    }

    return 0;
}
