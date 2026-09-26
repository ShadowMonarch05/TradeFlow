#ifndef PERSISTENCE_H
#define PERSISTENCE_H

#include "trade.h"

void saveTradeHistory(TradeNode *tradeHistory);

TradeNode *loadTradeHistory(void);

#endif