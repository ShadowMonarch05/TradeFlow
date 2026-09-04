#include <stdio.h>
#include <time.h>

#include "matching.h"
#include "trade.h"

void executeMatching(MaxHeap *buyHeap, MinHeap *sellHeap, TradeNode **tradeHistory)
{
    int tradeCount = 0;

    printf("\n========== MATCHING ENGINE ==========\n");

    /*
     * Process each supported stock independently.
     */
    for (int stock = TCS; stock <= ICICIBANK; stock++)
    {
        while (1)
        {
            int buyIndex =
                findBestBuyForStock(buyHeap, (Stock)stock);

            int sellIndex =
                findBestSellForStock(sellHeap, (Stock)stock);

            /*
             * No buy or sell order exists for this stock.
             */
            if (buyIndex == -1 || sellIndex == -1)
            {
                break;
            }

            Order *bestBuy = &buyHeap->orders[buyIndex];
            Order *bestSell = &sellHeap->orders[sellIndex];

            /*
             * The buy price must be greater than
             * or equal to the sell price.
             */
            if (bestBuy->price < bestSell->price)
            {
                break;
            }

            /*
             * Determine the quantity that can be traded.
             */
            int tradeQuantity;

            if (bestBuy->remainingQuantity <
                bestSell->remainingQuantity)
            {
                tradeQuantity = bestBuy->remainingQuantity;
            }
            else
            {
                tradeQuantity = bestSell->remainingQuantity;
            }

            /*
             * Create the trade.
             */
            Trade trade;

            trade.tradeID = generateTradeID();

            trade.buyOrderID = bestBuy->orderID;

            trade.sellOrderID = bestSell->orderID;

            trade.stock = bestBuy->stock;

            trade.price = bestSell->price;

            trade.quantity = tradeQuantity;
            
            trade.tradeTime = time(NULL);

            addTrade(tradeHistory, trade);

            /*
             * Update remaining quantities.
             */
            bestBuy->remainingQuantity -= tradeQuantity;

            bestSell->remainingQuantity -= tradeQuantity;

            printf("\n---------- TRADE EXECUTED ----------\n");

            printf("Trade ID: %d\n", trade.tradeID);

            printf("Buy Order ID: %d\n",
                   trade.buyOrderID);

            printf("Sell Order ID: %d\n",
                   trade.sellOrderID);

            printf("Price: %.2f\n",
                   trade.price);

            printf("Quantity: %d\n",
                   trade.quantity);

            printf("------------------------------------\n");

            tradeCount++;

            /*
             * Remove completely filled orders.
             */
            if (bestBuy->remainingQuantity == 0)
            {
                removeBuyOrderAt(buyHeap, buyIndex);
            }

            if (bestSell->remainingQuantity == 0)
            {
                removeSellOrderAt(sellHeap, sellIndex);
            }
        }
    }

    if (tradeCount == 0)
    {
        printf("\nNo trades were executed.\n");
    }
    else
    {
        printf("\nTotal trades executed: %d\n",
               tradeCount);
    }

    printf("====================================\n");
}