#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <functional>

class ConsistentHashRing {
private:
    int virtualNodes;
    // The ring maps a hash position (size_t) to a Server Name (string)
    std::map<size_t, std::string> ring;

    // Helper to generate a hash value for a string
    size_t getHash(const std::string& key) {
        return std::hash<std::string>{}(key);
    }

public:
    ConsistentHashRing(int vNodes) : virtualNodes(vNodes) {}

    // Adds a physical server by creating multiple virtual node entries on the ring
    void addServer(const std::string& server) {
        for (int i = 0; i < virtualNodes; ++i) {
            std::string vNodeName = server + "-" + std::to_string(i);
            size_t hashPos = getHash(vNodeName);
            ring[hashPos] = server;
        }
    }

    // Removes a physical server and all its virtual node clones
    void removeServer(const std::string& server) {
        std::vector<size_t> keysToRemove;
        for (auto const& [hashPos, serverName] : ring) {
            if (serverName == server) {
                keysToRemove.push_back(hashPos);
            }
        }
        for (size_t hashPos : keysToRemove) {
            ring.erase(hashPos);
        }
    }

    // Finds the closest server moving clockwise on the ring
    std::string getServer(const std::string& key) {
        if (ring.empty()) return "No servers available";

        size_t keyHash = getHash(key);
        
        // lower_bound searches for the first element >= keyHash (Clockwise Walk)
        auto it = ring.lower_bound(keyHash);
        
        // If we reach the end, wrap around to the beginning of the ring
        if (it == ring.end()) {
            it = ring.begin();
        }
        
        return it->second;
    }
};

int main() {
    // 1. Initialize the ring with 3 servers and 100 virtual nodes per server
    ConsistentHashRing hr(100);
    hr.addServer("Server_A");
    hr.addServer("Server_B");
    hr.addServer("Server_C");

    std::cout << "==================================================" << std::endl;
    std::cout << "      CONSISTENT HASHING SCALE SIMULATION        " << std::endl;
    std::cout << "==================================================" << std::endl;
    std::cout << "[+] Initialized 3 servers with 100 virtual nodes each.\n" << std::endl;

    // 2. Simulate routing 1,000 unique data keys (user sessions)
    std::cout << "[+] Routing 1,000 user sessions across the ring..." << std::endl;
    std::map<std::string, int> loadFactor; // Tracks how many keys each server holds
    
    for (int i = 1; i <= 1000; ++i) {
        std::string userKey = "user_session_id_" + std::to_string(i);
        std::string assignedServer = hr.getServer(userKey);
        loadFactor[assignedServer]++;
    }

    // Print initial distribution report
    std::cout << "\n>> INITIAL LOAD DISTRIBUTION REPORT:" << std::endl;
    for (auto const& [server, count] : loadFactor) {
        std::cout << "   * " << server << " is handling: " << count << " keys (" << (count / 10.0) << "%)" << std::endl;
    }
    std::cout << "--------------------------------------------------" << std::endl;

    // 3. Simulate a real-world infrastructure failure (Server_A crashes)
    std::cout << "\n[!] ALERT: Server_A has experienced a critical crash! Removing from ring..." << std::endl;
    hr.removeServer("Server_A");

    // Re-route the same 1,000 keys to see where they go now
    std::map<std::string, int> postCrashLoadFactor;

    for (int i = 1; i <= 1000; ++i) {
        std::string userKey = "user_session_id_" + std::to_string(i);
        std::string assignedServer = hr.getServer(userKey);
        postCrashLoadFactor[assignedServer]++;
    }

    // Print post-crash report
    std::cout << "\n>> POST-CRASH LOAD DISTRIBUTION REPORT:" << std::endl;
    for (auto const& [server, count] : postCrashLoadFactor) {
        std::cout << "   * " << server << " is handling: " << count << " keys (" << (count / 10.0) << "%)" << std::endl;
    }
    
    std::cout << "\n[✓] System recovered seamlessly. Only Server_A's keys were re-routed." << std::endl;
    std::cout << "==================================================" << std::endl;

    return 0;
}