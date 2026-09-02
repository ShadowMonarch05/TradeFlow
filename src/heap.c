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

Order extractMax(MaxHeap *heap)
{
    Order maxOrder = heap->orders[0];

    heap->orders[0] = heap->orders[heap->size - 1];
    heap->size--;

    int i = 0;

    while (1)
    {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int largest = i;

        if (left < heap->size &&
            hasHigherBuyPriority(&heap->orders[left],
                                 &heap->orders[largest]))
        {
            largest = left;
        }

        if (right < heap->size &&
            hasHigherBuyPriority(&heap->orders[right],
                                 &heap->orders[largest]))
        {
            largest = right;
        }

        if (largest == i)
        {
            break;
        }

        swapOrders(&heap->orders[i],
                   &heap->orders[largest]);

        i = largest;
    }

    return maxOrder;
}

int findBestBuyForStock(MaxHeap *heap, Stock stock)
{
    int bestIndex = -1;

    for (int i = 0; i < heap->size; i++)
    {
        if (heap->orders[i].stock != stock)
        {
            continue;
        }

        if (bestIndex == -1 ||
            hasHigherBuyPriority(&heap->orders[i],
                                 &heap->orders[bestIndex]))
        {
            bestIndex = i;
        }
    }

    return bestIndex;
}


int findBestSellForStock(MinHeap *heap, Stock stock)
{
    int bestIndex = -1;

    for (int i = 0; i < heap->size; i++)
    {
        if (heap->orders[i].stock != stock)
        {
            continue;
        }

        if (bestIndex == -1 ||
            hasHigherSellPriority(&heap->orders[i],
                                  &heap->orders[bestIndex]))
        {
            bestIndex = i;
        }
    }

    return bestIndex;
}

void removeBuyOrderAt(MaxHeap *heap, int index)
{
    if (index < 0 || index >= heap->size)
    {
        return;
    }

    heap->orders[index] = heap->orders[heap->size - 1];
    heap->size--;

    if (index == 0)
    {
        int current = index;

        while (1)
        {
            int left = 2 * current + 1;
            int right = 2 * current + 2;
            int largest = current;

            if (left < heap->size &&
                hasHigherBuyPriority(&heap->orders[left],
                                     &heap->orders[largest]))
            {
                largest = left;
            }

            if (right < heap->size &&
                hasHigherBuyPriority(&heap->orders[right],
                                     &heap->orders[largest]))
            {
                largest = right;
            }

            if (largest == current)
            {
                break;
            }

            swapOrders(&heap->orders[current],
                       &heap->orders[largest]);

            current = largest;
        }

        return;
    }

    int parent = (index - 1) / 2;

    if (hasHigherBuyPriority(&heap->orders[index],
                             &heap->orders[parent]))
    {
        int current = index;

        while (current > 0)
        {
            parent = (current - 1) / 2;

            if (hasHigherBuyPriority(&heap->orders[parent],
                                     &heap->orders[current]))
            {
                break;
            }

            swapOrders(&heap->orders[parent],
                       &heap->orders[current]);

            current = parent;
        }
    }
    else
    {
        int current = index;

        while (1)
        {
            int left = 2 * current + 1;
            int right = 2 * current + 2;
            int largest = current;

            if (left < heap->size &&
                hasHigherBuyPriority(&heap->orders[left],
                                     &heap->orders[largest]))
            {
                largest = left;
            }

            if (right < heap->size &&
                hasHigherBuyPriority(&heap->orders[right],
                                     &heap->orders[largest]))
            {
                largest = right;
            }

            if (largest == current)
            {
                break;
            }

            swapOrders(&heap->orders[current],
                       &heap->orders[largest]);

            current = largest;
        }
    }
}


void removeSellOrderAt(MinHeap *heap, int index)
{
    if (index < 0 || index >= heap->size)
    {
        return;
    }

    heap->orders[index] = heap->orders[heap->size - 1];
    heap->size--;

    if (index == 0)
    {
        int current = index;

        while (1)
        {
            int left = 2 * current + 1;
            int right = 2 * current + 2;
            int smallest = current;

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

            if (smallest == current)
            {
                break;
            }

            swapOrders(&heap->orders[current],
                       &heap->orders[smallest]);

            current = smallest;
        }

        return;
    }

    int parent = (index - 1) / 2;

    if (hasHigherSellPriority(&heap->orders[index],
                              &heap->orders[parent]))
    {
        int current = index;

        while (current > 0)
        {
            parent = (current - 1) / 2;

            if (hasHigherSellPriority(&heap->orders[parent],
                                      &heap->orders[current]))
            {
                break;
            }

            swapOrders(&heap->orders[parent],
                       &heap->orders[current]);

            current = parent;
        }
    }
    else
    {
        int current = index;

        while (1)
        {
            int left = 2 * current + 1;
            int right = 2 * current + 2;
            int smallest = current;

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

            if (smallest == current)
            {
                break;
            }

            swapOrders(&heap->orders[current],
                       &heap->orders[smallest]);

            current = smallest;
        }
    }
}