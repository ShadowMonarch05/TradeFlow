#ifndef HEAP_H
#define HEAP_H

#include "order.h"

#define MAX_ORDERS 100

/* Buy side - Max Heap */

typedef struct MaxHeap
{
    Order orders[MAX_ORDERS];
    int size;

} MaxHeap;


/* Sell side - Min Heap */

typedef struct MinHeap
{
    Order orders[MAX_ORDERS];
    int size;

} MinHeap;


/* Buy Heap Operations */

void initializeHeap(MaxHeap *heap);

int isHeapEmpty(MaxHeap *heap);

int isHeapFull(MaxHeap *heap);

void insertBuyOrder(MaxHeap *heap, Order order);

void displayBuyHeap(MaxHeap *heap);


/* Sell Heap Operations */

void initializeSellHeap(MinHeap *heap);

int isSellHeapEmpty(MinHeap *heap);

int isSellHeapFull(MinHeap *heap);

void insertSellOrder(MinHeap *heap, Order order);

void displaySellHeap(MinHeap *heap);

Order extractMin(MinHeap *heap);

#endif