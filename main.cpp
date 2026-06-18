#include <iostream>
#include <map>
#include <string>
#include <functional>

class ConsistentHashRing {
private:
    std::map<unsigned int, std::string> ring;
    int virtualNodeCount; // Number of virtual labels per physical server

    unsigned int getHash(const std::string& key) {
        std::hash<std::string> hasher;
        return hasher(key);
    }

public:
    // Constructor to set how many virtual nodes we want per server
    ConsistentHashRing(int vNodes) : virtualNodeCount(vNodes) {}

    // Add a server AND all its virtual nodes to the ring
    void addServer(const std::string& serverName) {
        for (int i = 0; i < virtualNodeCount; ++i) {
            // e.g., "Server_A-0", "Server_A-1", "Server_A-2"
            std::string vNodeName = serverName + "-" + std::to_string(i);
            unsigned int vNodeHash = getHash(vNodeName);
            ring[vNodeHash] = serverName; // Map the virtual hash back to the ACTUAL server name
        }
        std::cout << "[Server Added] " << serverName << " (with " << virtualNodeCount << " virtual nodes)" << std::endl;
    }

    // Remove a server and all its virtual nodes
    void removeServer(const std::string& serverName) {
        for (int i = 0; i < virtualNodeCount; ++i) {
            std::string vNodeName = serverName + "-" + std::to_string(i);
            unsigned int vNodeHash = getHash(vNodeName);
            ring.erase(vNodeHash);
        }
        std::cout << "[Server Removed] " << serverName << " completely removed." << std::endl;
    }

    std::string getServer(const std::string& dataKey) {
        if (ring.empty()) return "No servers available";

        unsigned int keyHash = getHash(dataKey);
        auto it = ring.lower_bound(keyHash);

        if (it == ring.end()) {
            it = ring.begin();
        }

        return it->second;
    }
};

int main() {
    // Initialize the ring where each physical server gets 3 virtual tokens
    ConsistentHashRing hr(3); 
    
    std::cout << "--- Populating Upgraded Hash Ring ---" << std::endl;
    hr.addServer("Server_A");
    hr.addServer("Server_B");
    hr.addServer("Server_C");
    std::cout << std::endl;

    std::cout << "--- Routing Requests with Better Balancing ---" << std::endl;
    std::cout << "'user_id_101' -> Routed to: " << hr.getServer("user_id_101") << std::endl;
    std::cout << "'user_id_202' -> Routed to: " << hr.getServer("user_id_202") << std::endl;
    std::cout << "'payment_token_abc' -> Routed to: " << hr.getServer("payment_token_abc") << std::endl;
    std::cout << "'session_key_999' -> Routed to: " << hr.getServer("session_key_999") << std::endl;
    
    return 0;
}