#include "../scae.h"

AlgoResult knapsack_fractional(int* weight, int* value, int n, int capacity) {
    if (n <= 0 || capacity <= 0) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "INVALID_INPUT");
        return r;
    }

    // value/weight ratio calculate karo har item ke liye
    double *ratioArr = (double*) malloc(sizeof(double) * n);
    int *sortedItems = (int*) malloc(sizeof(int) * n);

    if (ratioArr == NULL || sortedItems == NULL) {
        if (ratioArr != NULL) free(ratioArr);
        if (sortedItems != NULL) free(sortedItems);

        AlgoResult r = create_result(0);
        strcpy(r.status, "OOM");
        return r;
    }

    int initPos;
    for (initPos = 0; initPos < n; initPos++) {
        ratioArr[initPos] = (double) value[initPos] / (double) weight[initPos];
        sortedItems[initPos] = initPos;
    }

    // descending order mein sort karo - sabse zyada value/weight pehle
    int sortOuter;
    for (sortOuter = 0; sortOuter < n; sortOuter++) {
        int bestPos = sortOuter;

        int sortInner;
        for (sortInner = sortOuter + 1; sortInner < n; sortInner++) {
            if (ratioArr[sortedItems[sortInner]] > ratioArr[sortedItems[bestPos]]) {
                bestPos = sortInner;
            }
        }

        if (bestPos != sortOuter) {
            int swapTmp = sortedItems[sortOuter];
            sortedItems[sortOuter] = sortedItems[bestPos];
            sortedItems[bestPos] = swapTmp;
        }
    }

    AlgoResult r = create_result(2);
    r.steps = 0;
    strcpy(r.big_o, "O(n^2)");

    clock_t clkA = clock();

    double totalValue = 0.0;
    int bagSpace = capacity;
    int fullItemCount = 0;

    int pickPos;
    for (pickPos = 0; pickPos < n; pickPos++) {
        r.steps = r.steps + 1;

        if (bagSpace <= 0) {
            break;  // bag bhar gaya
        }

        int chosenItem = sortedItems[pickPos];

        if (weight[chosenItem] <= bagSpace) {
            // poora item lo
            totalValue = totalValue + (double) value[chosenItem];
            bagSpace = bagSpace - weight[chosenItem];
            fullItemCount = fullItemCount + 1;
        }
        else {
            // thoda hi lo - fractional part
            double fraction = (double) bagSpace / (double) weight[chosenItem];
            totalValue = totalValue + ((double) value[chosenItem] * fraction);
            bagSpace = 0;
        }
    }

    clock_t clkB = clock();
    r.time_ns = (double)(clkB - clkA) * 1e9 / (double)CLOCKS_PER_SEC;

    r.output[0] = (int)(totalValue * 100.0 + 0.5);  // *100 taaki decimal preserve ho
    r.output[1] = fullItemCount;
    r.outputSize = 2;

    int memAmt = sizeof(AlgoResult);
    memAmt = memAmt + (n * sizeof(double));
    memAmt = memAmt + (n * sizeof(int));
    memAmt = memAmt + (2 * sizeof(int));
    r.memory_used = memAmt;

    strcpy(r.status, "SUCCESS");

    free(ratioArr);
    free(sortedItems);
    return r;
}
