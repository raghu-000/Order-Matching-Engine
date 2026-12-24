# Stock Exchange Order Matching Engine

## Project Overview

A C++17-based stock exchange simulator that implements order matching using price-time priority. The project demonstrates practical applications of data structures, algorithms and financial market concepts.

## Features

- Buy and sell order book management
- Price-time priority-based order matching
- Market and limit order processing
- Partial order execution
- Order cancellation
- Duplicate order ID validation
- Handling of unmatched market orders

## Technologies Used

- C++17
- Standard Template Library (STL)
- Object-Oriented Programming
- Data Structures and Algorithms

## Data Structures

| Data Structure | Application |
|---|---|
| Ordered Map | Price-level management |
| Linked List | FIFO order execution |
| Set | Duplicate order ID detection |

## Working Principle

1. Accept incoming buy or sell orders.
2. Identify the best available opposite-side price.
3. Match orders using price-time priority.
4. Update remaining order quantities.
5. Remove fully executed orders.
6. Store unmatched limit orders in the order book.

## Project Structure

    Order-Matching-Engine/
    ├── book.cpp
    ├── orders.txt
    ├── README.md
    └── .gitignore

## Compilation and Execution

Compile the source code:

```bash
g++ -std=c++17 -O2 book.cpp -o book
```

Run using the sample input:

```bash
./book < orders.txt
```

## Sample Input

```text
S 1 101 4
S 2 101 5
S 3 100 2
B 4 101 8
C 2
B 5 0 3
```

## Expected Output

```text
FILL 4 3 100 2
FILL 4 1 101 4
FILL 4 2 101 2
CANCELLED
EXPIRED 3
```

## Test Results

| Test Case | Status |
|---|---|
| Price-time priority matching | Passed |
| Partial order execution | Passed |
| Order cancellation | Passed |
| Unmatched market order handling | Passed |
| Automated output verification | Passed |

The sample order sequence was successfully verified using GitHub Actions.

## Future Improvements

- Support for multiple trading instruments
- Faster order cancellation using an ID index
- Real-time order book visualization
- Large-scale performance benchmarking

## Scope

This is an educational financial market simulation operating on a single instrument, with no real trading execution.
