#include <stdio.h>

#include "heap.h"

#include "utils.h"

void initializeHeap(MaxHeap *heap)
{
    heap->size = 0;
}

int isHeapEmpty(MaxHeap *heap)
{
    return heap->size == 0;
}

int isHeapFull(MaxHeap *heap)
{
    return heap->size == MAX_ORDERS;
}

static void swapOrders(Order *a, Order *b)
{
    Order temp = *a;
    *a = *b;
    *b = temp;
}

static int hasHigherBuyPriority(Order *a, Order *b)
{
    if (a->price > b->price)
    {
        return 1;
    }

    if (a->price < b->price)
    {
        return 0;
    }

    return a->orderID < b->orderID;
}

static void heapifyUp(MaxHeap *heap, int index)
{
    while (index > 0)
    {
        int parentIndex = (index - 1) / 2;

        if (hasHigherBuyPriority(&heap->orders[parentIndex],
                                &heap->orders[index]))
            {
                break;
            }

        swapOrders(&heap->orders[parentIndex],
                   &heap->orders[index]);

        index = parentIndex;
    }
}

void insertBuyOrder(MaxHeap *heap, Order order)
{
    if (isHeapFull(heap))
    {
        printf("Buy order book is full!\n");
        return;
    }

    int index = heap->size;

    heap->orders[index] = order;

    heap->size++;

    heapifyUp(heap, index);
}

void displayBuyHeap(MaxHeap *heap)
{

    if (isHeapEmpty(heap))
    {
        printf("\nBuy Order Book is empty.\n");
        return;
    }

    printf("\n========== BUY ORDER BOOK ==========\n");

    for (int i = 0; i < heap->size; i++)
    {
        printf("Order ID: %d | Stock: %s | Price: %.2f | "
               "Quantity: %d\n",
               heap->orders[i].orderID,
               getStockName(heap->orders[i].stock),
               heap->orders[i].price,
               heap->orders[i].remainingQuantity);
    }

    printf("====================================\n");
}

static int hasHigherSellPriority(Order *a, Order *b)
{
    if (a->price < b->price)
    {
        return 1;
    }

    if (a->price > b->price)
    {
        return 0;
    }

    /* Same price: earlier order gets priority */
    return a->orderID < b->orderID;
}

void initializeSellHeap(MinHeap *heap)
{
    heap->size = 0;
}

int isSellHeapEmpty(MinHeap *heap)
{
    return heap->size == 0;
}

int isSellHeapFull(MinHeap *heap)
{
    return heap->size == MAX_ORDERS;
}

static void heapifyUpSell(MinHeap *heap, int index)
{
    while (index > 0)
    {
        int parentIndex = (index - 1) / 2;

        if (hasHigherSellPriority(&heap->orders[parentIndex],
                                   &heap->orders[index]))
        {
            break;
        }

        swapOrders(&heap->orders[parentIndex],
                   &heap->orders[index]);

        index = parentIndex;
    }
}

void insertSellOrder(MinHeap *heap, Order order)
{
    if (isSellHeapFull(heap))
    {
        printf("Sell order book is full!\n");
        return;
    }

    int index = heap->size;

    heap->orders[index] = order;

    heap->size++;

    heapifyUpSell(heap, index);
}

void displaySellHeap(MinHeap *heap)
{
    if (isSellHeapEmpty(heap))
    {
        printf("\nSell Order Book is empty.\n");
        return;
    }

    printf("\n========== SELL ORDER BOOK ==========\n");

    for (int i = 0; i < heap->size; i++)
    {
        printf("Order ID: %d | Stock: %s | Price: %.2f | "
               "Quantity: %d\n",
               heap->orders[i].orderID,
               getStockName(heap->orders[i].stock),
               heap->orders[i].price,
               heap->orders[i].remainingQuantity);
    }

    printf("=====================================\n");
}

Order extractMin(MinHeap *heap)
{
    Order minOrder = heap->orders[0];

    heap->orders[0] = heap->orders[heap->size - 1];
    heap->size--;

    int i = 0;

    while (1)
    {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;

        if (left < heap->size &&
            hasHigherSellPriority(&heap->orders[left],
                                   &heap->orders[smallest]))
        {
            smallest = left;
        }

        if (right < heap->size &&
            hasHigherSellPriority(&heap->orders[right],
                                   &heap->orders[smallest]))
        {
            smallest = right;
        }

        if (smallest == i)
        {
            break;
        }

        swapOrders(&heap->orders[i],
                   &heap->orders[smallest]);

        i = smallest;
    }

    return minOrder;
}