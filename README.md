# High-Scale Consistent Hashing Ring (C++)

A production-grade implementation of a **Distributed Consistent Hashing Ring** built in C++. This infrastructure project maps both application servers and incoming data streams onto a continuous mathematical topology to ensure fault-tolerant load balancing.



## Architectural Highlights
* **Red-Black Tree Topology:** Built using `std::map` to maintain sorted server hash positions, enabling logarithmic $O(\log (N \times V))$ routing lookups.
* **Hotspot Mitigation via Virtual Nodes:** Configured with 100 virtual node replicas per physical server to ensure mathematically uniform workload distribution.
* **Seamless Fault Tolerance:** Simulates node dropouts where only keys mapping to the crashed server are re-routed clockwise, eliminating total cluster data reshuffling.

---

## Scalability & Simulation Metrics
The system was verified by routing **1,000 unique user sessions** across a 3-node cluster, simulating a critical infrastructure crash midway through:

### 1. Uniform Initial Load Distribution
With 100 virtual nodes active, the workload was shared almost perfectly across the ring:
* `Server_A` handles: **328 keys** (32.8%)
* `Server_B` handles: **334 keys** (33.4%)
* `Server_C` handles: **338 keys** (33.8%)

### 2. Post-Crash Graceful Recovery (`Server_A` Fails)
Upon a simulated node crash, the ring instantly adjusted. `Server_A` keys cleanly rolled over clockwise to its active neighbors with **zero downtime or manual reshuffling**:
* `Server_B` handles: **522 keys** (52.2%)
* `Server_C` handles: **478 keys** (47.8%)

---

## Compilation & Execution
To compile and execute the simulation locally on your machine, use any standard C++17 compiler:

```bash
# Compile the infrastructure binary
g++ -std=c++17 main.cpp -o hash_ring

# Run the scale simulation
./hash_ring
