#include <stdio.h>
#include "order.h"
#include "heap.h"
#include "matching.h"
#include "trade.h"
#include "statistics.h"
#include "persistence.h"

void displayMenu(void)
{
    printf("\n=========================================\n");
    printf("              TradeFlow\n");
    printf(" Stock Exchange Order Matching Engine\n");
    printf("=========================================\n");

    printf("\n1. Add Buy Order");
    printf("\n2. Add Sell Order");
    printf("\n3. Display Order Book");
    printf("\n4. Execute Matching");
    printf("\n5. View Trade History");
    printf("\n6. Market Statistics");
    printf("\n7. Save Trade History");
    printf("\n8. Exit");

    printf("\n\nEnter your choice: ");
}

int main(void)
{
    int choice;
    
    MaxHeap buyHeap;
    initializeHeap(&buyHeap);

    MinHeap sellHeap;
    initializeSellHeap(&sellHeap);

    TradeNode *tradeHistory = loadTradeHistory();

    do
    {
        displayMenu();

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid choice! Please enter a number from 1 to 8.\n");

            while (getchar() != '\n');

            continue;
        }

        switch (choice)
        {
            case 1:
                addOrder(BUY, &buyHeap, NULL);
                break;

            case 2:
                addOrder(SELL, NULL, &sellHeap);
                break;

           case 3:
                displayBuyHeap(&buyHeap);
                displaySellHeap(&sellHeap);
                break;

            case 4:
                executeMatching(&buyHeap, &sellHeap, &tradeHistory);
                break;

            case 5:
                displayTradeHistory(tradeHistory);
                break;

            case 6:
                displayMarketStatistics(tradeHistory);
                break;

            case 7:
                saveTradeHistory(tradeHistory);
                break;

            case 8:
                printf("\nThank you for using TradeFlow!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 8);

    return 0;
}