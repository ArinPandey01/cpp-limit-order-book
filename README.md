# Limit Order Book (C++)

A low-latency Limit Order Book (LOB) and Matching Engine implemented in C++17. This engine implements strict **Price-Time Priority** matching and is designed to simulate High-Frequency Trading (HFT) environments.

## Performance
Benchmarked on a standard consumer laptop (Single-threaded):
- **Throughput:** ~2.2 Million Orders / Second
- **Latency:** ~450 nanoseconds / Order

## Benchmarking Methodology
The performance metrics represent the **internal processing latency** of the matching engine core (no network I/O).
- **Dataset:** 1,000,000 statically generated orders.
- **Distribution:** Gaussian Price Distribution (Mean: $100, StdDev: $5) to simulate realistic order overlaps and matching.
- **Mix:** ~50% Aggressive orders (Market takers) / ~50% Passive orders (Limit makers).
- **Measurement:** Wall-clock time of the main matching loop (excluding random number generation).

## Architecture
- **Core Logic:** `std::map` (RB-Tree) for price levels, ensuring ordered execution.
- **Order Management:** `std::list` for O(1) insertion/deletion at specific price levels to maintain Time Priority.
- **Memory:** Separated `Order` and `Limit` structures to mimic Level 2 Market Data architecture.

## Directory Structure
```text
├── include/        # Header files 
│   └── engine/     # Order, Limit, and Engine definitions
├── src/            # Source files
│   ├── engine/     # Matching logic
│   └── simulation/ # Main Function
└── CMakeLists.txt  # Build system
```

## How to Build & Run

**Prerequisites:** CMake 3.10+, C++17 Compiler (GCC/Clang)

```bash
mkdir build
cd build
cmake ..
make

# Run the simulation benchmark
./simulate
```

## Future Optimizations
Current implementation uses node-based containers (`std::map`, `std::list`). For production HFT systems targeting <100ns latency, the next steps would be:
1. Replacing `std::map` with a pre-allocated `std::vector` (Flat Map) to improve cache locality.
2. Implementing a custom memory pool arena to eliminate `malloc`/`free` overhead on the hot path.
