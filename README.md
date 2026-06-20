# High-Performance Limit Order Book (LOB) Engine

A low-latency Limit Order Book matching engine built in C++ to simulate real-time exchange liquidity and order execution.

## Architecture & Performance
In quantitative trading, matching engines must process thousands of orders per second while maintaining strict **Price-Time Priority**. 

This engine utilizes optimized C++ Standard Template Library (STL) data structures to achieve this:
* **Price Levels:** Managed via `std::map` (Red-Black Trees) to ensure $O(\log n)$ time complexity for insertions and lookups, keeping the bid/ask spreads constantly sorted.
* **Time Priority (Queue):** Each price level maps to a `std::list` (doubly-linked list), providing $O(1)$ time complexity for pushing new orders to the back of the queue and popping filled orders from the front.

## Core Features
* **Aggressive Matching:** Dynamically resolves spread crosses (e.g., when a market buy order hits resting limit sell orders).
* **Partial Fills:** Automatically calculates remaining order quantities and leaves unfilled liquidity on the book.
* **Zero Dependencies:** Built entirely with standard C++17, requiring no external networking or parsing libraries.

## Build Instructions
1. `git clone <your-repo-link>`
2. `cd limit-order-book`
3. `g++ -std=c++17 orderbook.cpp -o orderbook`
4. `./orderbook.exe`
