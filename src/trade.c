#include "trade.h"

static int nextTradeID = 1;

int generateTradeID(void)
{
    return nextTradeID++;
}