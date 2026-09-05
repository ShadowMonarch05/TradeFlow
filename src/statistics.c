#include <stdio.h>

#include "statistics.h"
#include "utils.h"

void displayMarketStatistics(TradeNode *tradeHistory)
{
    if (tradeHistory == NULL)
    {
        printf("\nNo trades available for statistics.\n");
        return;
    }

    int totalTrades = 0;
    int totalVolume = 0;

    int stockTradeCount[5] = {0};
    int stockVolume[5] = {0};

    float lastTradedPrice[5] = {0};

    TradeNode *current = tradeHistory;

    while (current != NULL)
    {
        int stockIndex = current->trade.stock;

        totalTrades++;
        totalVolume += current->trade.quantity;

        stockTradeCount[stockIndex]++;
        stockVolume[stockIndex] += current->trade.quantity;

        lastTradedPrice[stockIndex] = current->trade.price;

        current = current->next;
    }

    printf("\n========== MARKET STATISTICS ==========\n");

    printf("Total Trades        : %d\n", totalTrades);
    printf("Total Traded Volume  : %d\n", totalVolume);

    printf("\n");

    for (int stock = TCS; stock <= ICICIBANK; stock++)
    {
        if (stockTradeCount[stock] == 0)
        {
            continue;
        }

        printf("%s\n", getStockName((Stock)stock));
        printf("  Trades            : %d\n",
               stockTradeCount[stock]);

        printf("  Volume            : %d\n",
               stockVolume[stock]);

        printf("  Last Traded Price : %.2f\n",
               lastTradedPrice[stock]);

        printf("\n");
    }

    printf("========================================\n");
}