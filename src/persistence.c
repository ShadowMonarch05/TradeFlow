#include <stdio.h>

#include "persistence.h"
#include "utils.h"

void saveTradeHistory(TradeNode *tradeHistory)
{
    FILE *file = fopen("trades.txt", "w");

    if (file == NULL)
    {
        printf("Unable to open trades.txt for writing.\n");
        return;
    }

    TradeNode *current = tradeHistory;

    while (current != NULL)
    {
        fprintf(file,
                "%d %d %d %d %.2f %d %ld\n",
                current->trade.tradeID,
                current->trade.buyOrderID,
                current->trade.sellOrderID,
                current->trade.stock,
                current->trade.price,
                current->trade.quantity,
                (long)current->trade.tradeTime);

        current = current->next;
    }

    fclose(file);

    printf("\nTrade history saved successfully to trades.txt\n");
}

TradeNode *loadTradeHistory(void)
{
    FILE *file = fopen("trades.txt", "r");

    if (file == NULL)
    {
        return NULL;
    }

    TradeNode *head = NULL;

    Trade trade;

    while (fscanf(file,
                  "%d %d %d %d %f %d %ld",
                  &trade.tradeID,
                  &trade.buyOrderID,
                  &trade.sellOrderID,
                  (int *)&trade.stock,
                  &trade.price,
                  &trade.quantity,
                  (long *)&trade.tradeTime) == 7)
    {
        addTrade(&head, trade);
    }

    fclose(file);

    return head;
}