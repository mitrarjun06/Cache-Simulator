# Cache Replacement Policy Simulator (C++)

A C++ console simulator that evaluates and compares **FIFO** (First-In, First-Out) and **LRU** (Least Recently Used) page-replacement policies against a page-access trace. It prints step-by-step cache contents (`HIT` / `MISS`), a formatted comparison table, and the best-performing policy by hit rate.

## Features

- **Polymorphic Cache Policies:** Abstract `CachePolicy` interface with `std::unique_ptr`-managed implementations.
- **O(1) Average Operations:** Combines `std::list` with `std::unordered_map<int, std::list<int>::iterator>` for lookups and evictions.
  - `FifoCache`: Evicts the oldest inserted page when capacity is full.
  - `LruCache`: Moves accessed pages to the front via `std::list::splice` and evicts the least recently used page from the back.
- **Zero-Capacity Guard:** Safely handles `capacity <= 0` by returning misses without modifying cache state.
- **Trace & Summary Output:** Optional verbose step logging plus a fixed-precision comparison table (`Hits`, `Misses`, `Hit Rate`, `Miss Rate`).

## Architecture & Complexity

| Component | Role | Time Complexity (`access`) |
| :--- | :--- | :--- |
| `CachePolicy` | Abstract base class defining `name()`, `access()`, and `contents()`. | — |
| `FifoCache` | Queue-ordered cache using `order_` (`std::list`) and `map_`. | O(1) average |
| `LruCache` | Recency-ordered cache using `recency_` (`std::list`) and `map_`. | O(1) average |
| `SimulationResult` | Stores metrics and computes `hitRate()` / `missRate()`. | O(1) |
| `simulate()` | Runs a trace against a policy and optionally prints each step. | O(N · C) for printing contents |
| `printComparisonTable()` | Renders the side-by-side summary table. | O(P) |

## Getting Started

### Prerequisites

- A C++14 (or newer) compiler supporting `std::make_unique` (e.g., `g++`, `clang++`, MSVC).

### Build & Run

```bash
g++ -std=c++17 -Wall -Wextra -O2 -o cache_sim cache_sim.cpp
./cache_sim
