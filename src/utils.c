#include <stdio.h>
#include "utils.h"

void displayStocks(void)
{
    printf("\nAvailable Stocks\n");
    printf("-------------------------\n");
    printf("1. TCS\n");
    printf("2. INFY\n");
    printf("3. RELIANCE\n");
    printf("4. HDFCBANK\n");
    printf("5. ICICIBANK\n");
}

const char *getStockName(Stock stock)
{
    switch (stock)
    {
        case TCS:
            return "TCS";

        case INFY:
            return "INFY";

        case RELIANCE:
            return "RELIANCE";

        case HDFCBANK:
            return "HDFCBANK";

        case ICICIBANK:
            return "ICICIBANK";

        default:
            return "UNKNOWN";
    }
}