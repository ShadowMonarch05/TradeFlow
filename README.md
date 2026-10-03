# TradeFlow

TradeFlow is a stock exchange order matching engine developed in C as a Data Structures and Algorithms mini-project.

The system simulates a simplified stock market where traders can place buy and sell orders. Orders are organized using heaps and matched according to price-time priority. Executed trades are stored in a linked list and can be saved to and loaded from a file.

## Features

- Add BUY and SELL orders
- Support for multiple stocks:
  - TCS
  - INFY
  - RELIANCE
  - HDFCBANK
  - ICICIBANK
- Max Heap for buy orders
- Min Heap for sell orders
- Price-time priority matching
- Stock-specific order matching
- Full and partial order execution
- Trade history using a linked list
- Market statistics
- Trade history persistence using file handling
- Input validation
- Continuous trade ID generation across saved trade history

## Data Structures & Algorithms

### Max Heap

Buy orders are stored in a Max Heap.

Priority:

1. Higher price
2. Earlier order ID when prices are equal

This ensures that the highest-priced buy order receives priority.

### Min Heap

Sell orders are stored in a Min Heap.

Priority:

1. Lower price
2. Earlier order ID when prices are equal

This ensures that the lowest-priced sell order receives priority.

### Linked List

Executed trades are stored in a singly linked list.

Each trade contains:

- Trade ID
- Buy Order ID
- Sell Order ID
- Stock
- Execution price
- Quantity
- Timestamp

### Matching Algorithm

For each stock, the matching engine:

1. Finds the highest-priority buy order.
2. Finds the highest-priority sell order.
3. Checks whether the buy price is greater than or equal to the sell price.
4. Executes the trade at the resting sell order's price.
5. Updates the remaining quantities.
6. Removes fully filled orders.
7. Continues until no further match is possible.

Partial fills are supported when the quantities of the two orders differ.

## Project Structure

```text
TradeFlow/
├── include/
│   ├── order.h
│   ├── heap.h
│   ├── matching.h
│   ├── trade.h
│   ├── statistics.h
│   └── persistence.h
│
├── src/
│   ├── main.c
│   ├── order.c
│   ├── heap.c
│   ├── matching.c
│   ├── trade.c
│   ├── statistics.c
│   └── persistence.c
│
├── .gitignore
└── README.md
```

## Compilation

Compile the project using GCC:

```bash
gcc -Wall -Wextra -Iinclude src/*.c -o TradeFlow
```

Run the program:

```bash
./TradeFlow
```

## Menu

```text
1. Add Buy Order
2. Add Sell Order
3. Display Order Book
4. Execute Matching
5. View Trade History
6. Market Statistics
7. Save Trade History
8. Exit
```

## Persistence

TradeFlow saves executed trade history to:
trades.txt

The file is generated automatically when trade history is saved.

When TradeFlow is restarted, previously saved trades can be loaded and viewed again.

Generated runtime files are excluded from version control using .gitignore.

## Example

A simplified matching scenario:

```text
BUY  TCS @ ₹3600 × 10
SELL TCS @ ₹3500 × 5
```

Since the buy price is greater than the sell price, the orders can be matched.

Result:

```text
Trade Price: ₹3500
Trade Quantity: 5
```

The remaining quantity of the buy order becomes:

```text
10 - 5 = 5
```

## Market Statistics

TradeFlow provides:

- Total number of trades
- Total traded volume
- Number of trades per stock
- Traded volume per stock
- Last traded price per stock

## Input Validation

The system validates:

- Stock selection
- Price values
- Order quantities
- Menu choices
- Invalid non-numeric menu input

Invalid orders are rejected without being added to the order book.

## Technologies

- C
- GCC
- Data Structures & Algorithms
- File Handling
- Git & GitHub

## Future Scope

Possible future improvements include:

- Order cancellation
- More advanced order types
- Persistent order books
- Real-time market data integration
- Database storage
- Graphical user interface
- Network-based trading simulation

## Author

Developed as a Data Structures & Algorithms mini-project.