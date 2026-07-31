#ifndef HISTORY_H
#define HISTORY_H

#include <time.h>

typedef struct Trade
{
    int tradeID;

    int buyOrderID;

    int sellOrderID;

    char stockSymbol[10];

    float executionPrice;

    int quantity;

    time_t timestamp;

    struct Trade *next;

} Trade;

#endif