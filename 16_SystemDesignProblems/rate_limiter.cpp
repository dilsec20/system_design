#include <iostream>
#include <chrono>
#include <thread>
#include <mutex>
#include <string>

using namespace std;

// The Token Bucket Algorithm is the industry standard for API Rate Limiting.
// Used by Amazon API Gateway, Stripe, NGINX, etc.
class TokenBucketRateLimiter {
private:
    double max_bucket_capacity;
    double refill_rate_per_second;
    
    double current_tokens;
    long long last_refill_timestamp_ms;
    
    mutex mtx; // Important: Rate limiters must be thread-safe!

    long long current_time_ms() {
        return chrono::duration_cast<chrono::milliseconds>(
            chrono::system_clock::now().time_since_epoch()
        ).count();
    }

    void refill_tokens() {
        long long current_time = current_time_ms();
        long long time_elapsed = current_time - last_refill_timestamp_ms;

        // Calculate how many tokens to add based on time elapsed
        double tokens_to_add = (time_elapsed / 1000.0) * refill_rate_per_second;

        // If enough time passed to add at least 1 token...
        if (tokens_to_add > 0) {
            // Add tokens, but strictly cap it at the maximum bucket capacity
            current_tokens = min(max_bucket_capacity, current_tokens + tokens_to_add);
            last_refill_timestamp_ms = current_time;
        }
    }

public:
    // E.g., Allow bursts of 10 requests, refilled at 2 requests per second.
    TokenBucketRateLimiter(double max_capacity, double refill_rate) 
        : max_bucket_capacity(max_capacity), refill_rate_per_second(refill_rate) {
        
        current_tokens = max_capacity; // Start with a full bucket
        last_refill_timestamp_ms = current_time_ms();
    }

    bool allow_request(int tokens_requested = 1) {
        lock_guard<mutex> lock(mtx);
        
        // 1. First, see if we generated any new tokens while waiting!
        refill_tokens();

        // 2. Do we have enough tokens?
        if (current_tokens >= tokens_requested) {
            current_tokens -= tokens_requested;
            cout << "✅ Request ALLOWED! (Remaining tokens: " << current_tokens << ")\n";
            return true;
        } else {
            cout << "❌ HTTP 429 TOO MANY REQUESTS! (Tokens available: " << current_tokens << ")\n";
            return false;
        }
    }
};


int main() {
    cout << "--- Initializing API Rate Limiter ---\n";
    cout << "Capacity: 3 Tokens. Refill Rate: 1 Token per second.\n\n";

    TokenBucketRateLimiter api_gateway(3, 1.0);

    // Simulate 5 instant rapid-fire requests
    for (int i = 1; i <= 5; ++i) {
        cout << "[0s] Request " << i << ": ";
        api_gateway.allow_request();
    }

    cout << "\n--- Waiting for 2.5 seconds to refill bucket... ---\n";
    this_thread::sleep_for(chrono::milliseconds(2500));

    // After 2.5 seconds, we should have generated 2.5 new tokens. bucket size is 2.5
    for (int i = 6; i <= 8; ++i) {
        cout << "[2.5s] Request " << i << ": ";
        api_gateway.allow_request();
    }

    return 0;
}
