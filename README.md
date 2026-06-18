# Consistent Hashing over a Distributed Ring (C++)

A high-performance C++ implementation of Consistent Hashing with **Virtual Nodes**, modeled directly after David Karger's foundational 1997 research paper: *"Consistent Hashing and Random Trees"*.

## 🚀 The Problem Solved
In standard distributed systems, mapping data to servers using a traditional modulo operation (`hash(key) % N`) breaks catastrophically whenever a server is added or removed, causing massive data migration overhead. 

This project solves that by mapping both servers and data keys onto a continuous **360° Hash Ring**. When a server fails, only its immediate neighbor handles the split load, preserving the stability of the rest of the cluster.

## 🛠️ Key Architectural Features
* **Logarithmic Data Routing ($O(\log N)$):** Utilizes the C++ Standard Template Library (`std::map::lower_bound`) to execute clockwise binary searches along the ring topology.
* **Virtual Nodes for Load Balancing:** Minimizes data hotspots by creating multiple virtual tokens per physical machine, ensuring uniform distribution across the keyspace.
* **Dynamic Node Scalability:** Supports hot-swapping servers (`addServer`, `removeServer`) in an active simulation environment without service interruption.

## 💻 Compilation & Execution
To compile and run this system locally, use any modern C++ compiler supporting C++17 standards:

```bash
# Compile the system
g++ -std=c++17 main.cpp -o hash_ring

# Execute the simulation
./hash_ring