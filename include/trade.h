#ifndef TRADE_H
#define TRADE_H

#include "order.h"
#include <time.h>

typedef struct
{
    int tradeID;

    int buyOrderID;
    int sellOrderID;

    Stock stock;

    float price;

    int quantity;

    time_t tradeTime;

} Trade;

int generateTradeID(void);

#endif