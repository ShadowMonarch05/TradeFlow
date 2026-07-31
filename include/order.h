#ifndef ORDER_H
#define ORDER_H

#include <time.h>

#define MAX_TRADER_NAME 50
#define MAX_STOCK_SYMBOL 10

typedef enum
{
    BUY,
    SELL
} OrderType;

typedef struct
{
    int orderID;

    char traderName[MAX_TRADER_NAME];

    char stockSymbol[MAX_STOCK_SYMBOL];

    OrderType orderType;

    float price;

    int quantity;

    int remainingQuantity;

    time_t timestamp;

} Order;

#endif