#ifndef ORDER_H
#define ORDER_H

#include <time.h>

#define MAX_TRADER_NAME 50

typedef struct MaxHeap MaxHeap;
typedef struct MinHeap MinHeap;

typedef enum
{
    BUY,
    SELL
} OrderType;

typedef enum
{
    TCS,
    INFY,
    RELIANCE,
    HDFCBANK,
    ICICIBANK
} Stock;

typedef struct
{
    int orderID;

    char traderName[MAX_TRADER_NAME];

    Stock stock;

    OrderType orderType;

    float price;

    int quantity;

    int remainingQuantity;

    time_t timestamp;

} Order;

void addOrder(OrderType type, MaxHeap *buyHeap, MinHeap *sellHeap);

#endif