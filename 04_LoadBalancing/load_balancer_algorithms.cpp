#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Represents a backend API Server
struct Server {
    string ip;
    int weight; // For Weighted Round Robin
    int active_connections = 0; // For Least Connections
};

class LoadBalancer {
private:
    vector<Server> servers;
    int current_index = 0;

public:
    LoadBalancer(const vector<Server>& s) : servers(s) {}

    // 1. Simple Round Robin
    // Evenly distributes traffic sequentially
    string round_robin() {
        if (servers.empty()) return "No servers available.";
        string selected_ip = servers[current_index].ip;
        current_index = (current_index + 1) % servers.size();
        return selected_ip;
    }

    // 2. Weighted Round Robin
    // Useful when Server 1 has 32GB RAM and Server 2 has 8GB RAM
    string weighted_round_robin() {
        if (servers.empty()) return "No servers available.";
        
        int total_weight = 0;
        for (const auto& s : servers) total_weight += s.weight;

        // Logic to simulate weighted distribution
        int random_weight = rand() % total_weight;
        int current_weight_sum = 0;
        
        for (const auto& s : servers) {
            current_weight_sum += s.weight;
            if (random_weight < current_weight_sum) {
                return s.ip;
            }
        }
        return servers[0].ip;
    }

    // 3. Least Connections
    // Routes traffic to the server doing the least amount of work
    string least_connections() {
        if (servers.empty()) return "No servers available.";
        
        int min_index = 0;
        for (size_t i = 1; i < servers.size(); ++i) {
            if (servers[i].active_connections < servers[min_index].active_connections) {
                min_index = i;
            }
        }
        
        // Simulate adding a connection to the chosen server
        servers[min_index].active_connections++;
        return servers[min_index].ip;
    }
};

int main() {
    srand(time(0));
    vector<Server> pool = {
        {"192.168.1.10", 3, 50}, 
        {"192.168.1.11", 1, 10}, 
        {"192.168.1.12", 2, 80}
    };

    LoadBalancer lb(pool);

    cout << "--- Round Robin Routing ---\n";
    for(int i=0; i<4; i++) cout << "Request routed to: " << lb.round_robin() << "\n";

    cout << "\n--- Weighted Round Robin Routing ---\n";
    for(int i=0; i<10; i++) cout << "Request routed to: " << lb.weighted_round_robin() << "\n";

    cout << "\n--- Least Connections Routing ---\n";
    cout << "Request routed to: " << lb.least_connections() << " (Initial lowest was 192.168.1.11)\n";

    return 0;
}
