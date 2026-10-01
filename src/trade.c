#include <stdio.h>
#include <stdlib.h>

#include "trade.h"
#include "utils.h"

static int nextTradeID = 1;

int generateTradeID(void)
{
    return nextTradeID++;
}

TradeNode *createTradeNode(Trade trade)
{
    TradeNode *newNode = malloc(sizeof(TradeNode));

    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    newNode->trade = trade;
    newNode->next = NULL;

    return newNode;
}

void addTrade(TradeNode **head, Trade trade)
{
    if (trade.tradeID >= nextTradeID)
    {
        nextTradeID = trade.tradeID + 1;
    }
    TradeNode *newNode = createTradeNode(trade);

    if (newNode == NULL)
    {
        return;
    }

    if (*head == NULL)
    {
        *head = newNode;
        return;
    }

    TradeNode *current = *head;

    while (current->next != NULL)
    {
        current = current->next;
    }

    current->next = newNode;
}

void displayTradeHistory(TradeNode *head)
{
    if (head == NULL)
    {
        printf("\nTrade History is empty.\n");
        return;
    }

    printf("\n========== TRADE HISTORY ==========\n");

    TradeNode *current = head;

    while (current != NULL)
    {
        printf("Trade ID: %d | "
               "Buy Order: %d | "
               "Sell Order: %d | "
               "Stock: %s | "
               "Price: %.2f | "
               "Quantity: %d\n",
               current->trade.tradeID,
               current->trade.buyOrderID,
               current->trade.sellOrderID,
               getStockName(current->trade.stock),
               current->trade.price,
               current->trade.quantity);

        current = current->next;
    }

    printf("==================================\n");
}