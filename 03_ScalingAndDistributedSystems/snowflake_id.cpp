#include <iostream>
#include <chrono>
#include <mutex>
#include <stdexcept>

class SnowflakeIDGenerator {
private:
    // Constants for Snowflake
    const long long EPOCH = 1609459200000LL; // Custom Epoch (e.g., Jan 1, 2021)
    
    // Number of bits allocated to each component
    const int NODE_ID_BITS = 10;
    const int SEQUENCE_BITS = 12;

    // Maximum values
    const long long MAX_NODE_ID = (1LL << NODE_ID_BITS) - 1;
    const long long MAX_SEQUENCE = (1LL << SEQUENCE_BITS) - 1;

    // Shifts
    const int NODE_ID_SHIFT = SEQUENCE_BITS;
    const int TIMESTAMP_SHIFT = SEQUENCE_BITS + NODE_ID_BITS;

    // State
    long long node_id;
    long long sequence = 0LL;
    long long last_timestamp = -1LL;
    std::mutex mtx;

    long long current_timestamp() {
        return std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()
        ).count();
    }

    long long wait_for_next_millis(long long last_ts) {
        long long timestamp = current_timestamp();
        while (timestamp <= last_ts) {
            timestamp = current_timestamp();
        }
        return timestamp;
    }

public:
    SnowflakeIDGenerator(long long node_id) {
        if (node_id < 0 || node_id > MAX_NODE_ID) {
            throw std::invalid_argument("Node ID out of bounds");
        }
        this->node_id = node_id;
    }

    long long next_id() {
        std::lock_guard<std::mutex> lock(mtx);

        long long timestamp = current_timestamp();

        if (timestamp < last_timestamp) {
            throw std::runtime_error("Clock moved backwards. Refusing to generate id.");
        }

        if (timestamp == last_timestamp) {
            // Same millisecond, increment sequence
            sequence = (sequence + 1) & MAX_SEQUENCE;
            if (sequence == 0) {
                // Sequence exhausted, wait for next millisecond
                timestamp = wait_for_next_millis(last_timestamp);
            }
        } else {
            // New millisecond, reset sequence
            sequence = 0;
        }

        last_timestamp = timestamp;

        // Bitwise OR to combine components into a 64-bit ID
        return ((timestamp - EPOCH) << TIMESTAMP_SHIFT) |
               (node_id << NODE_ID_SHIFT) |
               sequence;
    }
};

int main() {
    // Instantiate generator on Node 1
    SnowflakeIDGenerator generator(1);

    std::cout << "--- Emulating Distributed Unique ID Generation (Twitter Snowflake) ---\n";
    for (int i = 0; i < 5; ++i) {
        long long id = generator.next_id();
        std::cout << "Generated ID: " << id << "\n";
    }

    return 0;
}
