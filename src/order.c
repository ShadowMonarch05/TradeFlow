#include <stdio.h>
#include <string.h>
#include <time.h>

#include "order.h"
#include "utils.h"
#include "heap.h"

static int nextOrderID = 1;

void addOrder(OrderType type, MaxHeap *buyHeap, MinHeap *sellHeap)
{
    Order order;
    
    order.orderType = type;

    order.remainingQuantity = 0;

    order.timestamp = time(NULL);

    printf("\nEnter Trader Name: ");
    scanf("%49s", order.traderName);

    displayStocks();

    int choice;

    printf("\nChoose Stock (1-5): ");

    if (scanf("%d", &choice) != 1)
    {
        printf("\nInvalid stock selection!\n");

        while (getchar() != '\n');

        return;
    }

    if (choice < 1 || choice > 5)
    {
        printf("\nInvalid stock!\n");
        return;
    }

    order.stock = (Stock)(choice - 1);

    printf("Enter Price: ");

    if (scanf("%f", &order.price) != 1)
    {
        printf("\nInvalid price!\n");

        while (getchar() != '\n');

        return;
    }

    if (order.price <= 0)
    {
        printf("\nPrice must be greater than 0.\n");
        return;
    }

    printf("Enter Quantity: ");

    if (scanf("%d", &order.quantity) != 1)
    {
        printf("\nInvalid quantity!\n");

        while (getchar() != '\n');

        return;
    }

    if (order.quantity <= 0)
    {
        printf("\nQuantity must be greater than 0.\n");
        return;
    }

    order.orderID = nextOrderID++;

    order.remainingQuantity = order.quantity;

    printf("\n===============================\n");

    printf("Order Created Successfully!\n");

    printf("-------------------------------\n");

    printf("Order ID : %d\n", order.orderID);

    printf("Trader   : %s\n", order.traderName);

    printf("Stock    : %s\n", getStockName(order.stock));

    printf("Type     : %s\n",
           order.orderType == BUY ? "BUY" : "SELL");

    printf("Price    : %.2f\n", order.price);

    printf("Quantity : %d\n", order.quantity);

    printf("===============================\n");

    if (type == BUY)
    {
        insertBuyOrder(buyHeap, order);

        printf("\nBuy order added to the order book.\n");
    }
    else
    {
        insertSellOrder(sellHeap, order);

        printf("\nSell order added to the order book.\n");
    }
}