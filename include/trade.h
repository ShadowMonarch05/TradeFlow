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

typedef struct TradeNode
{
    Trade trade;
    struct TradeNode *next;

} TradeNode;

int generateTradeID(void);

TradeNode *createTradeNode(Trade trade);

void addTrade(TradeNode **head, Trade trade);

void displayTradeHistory(TradeNode *head);

#endif