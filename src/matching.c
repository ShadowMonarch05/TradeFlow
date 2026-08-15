#include <stdio.h>

#include "matching.h"

void executeMatching(MaxHeap *buyHeap, MinHeap *sellHeap)
{
    printf("\n========== MATCHING ENGINE ==========\n");

    if (isHeapEmpty(buyHeap))
    {
        printf("No buy orders available.\n");
        return;
    }

    if (isSellHeapEmpty(sellHeap))
    {
        printf("No sell orders available.\n");
        return;
    }

    printf("Matching engine is ready.\n");

    printf("Best Buy Price: %.2f\n",
           buyHeap->orders[0].price);

    printf("Best Sell Price: %.2f\n",
           sellHeap->orders[0].price);

    printf("=====================================\n");
}