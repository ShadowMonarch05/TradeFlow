#ifndef MATCHING_H
#define MATCHING_H

#include "heap.h"
#include "trade.h"

void executeMatching(MaxHeap *buyHeap, MinHeap *sellHeap, TradeNode **tradeHistory);

#endif