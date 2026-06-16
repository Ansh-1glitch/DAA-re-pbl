#include "../scae.h"

AlgoResult knapsack_01(int* weight, int* value, int n, int capacity) {
    if (n <= 0 || capacity <= 0) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "INVALID_INPUT");
        return r;
    }
    if ((long long) n * capacity > 10000000L) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "TOO_LARGE");
        strcpy(r.big_o, "O(nW)");
        return r;
    }

    int rowWidth = capacity + 1;
    long tableCells = (long)(n + 1) * rowWidth;
    int *dpTable = (int*) calloc(tableCells, sizeof(int));

    if (dpTable == NULL) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "OOM");
        return r;
    }

    clock_t clkA = clock();
    long opCount = 0;

    // DP table fill karo - 0/1 knapsack
    int row;
    for (row = 1; row <= n; row++) {
        int cap;
        for (cap = 0; cap <= capacity; cap++) {
            opCount = opCount + 1;

            long skipCell = (long)(row - 1) * rowWidth + cap;
            int skipVal = dpTable[skipCell];

            long curCell = (long) row * rowWidth + cap;
            dpTable[curCell] = skipVal;  // item skip karo - same value

            int thisWeight = weight[row - 1];
            if (thisWeight <= cap) {
                long takeCell = (long)(row - 1) * rowWidth + (cap - thisWeight);
                int takeVal = dpTable[takeCell] + value[row - 1];

                if (takeVal > dpTable[curCell]) {
                    dpTable[curCell] = takeVal;  // item lo - better hai
                }
            }
        }
    }

    clock_t clkB = clock();

    int bestVal = dpTable[(long) n * rowWidth + capacity];

    // backtrack karo - konse items liye?
    int *chosenItems = (int*) malloc(sizeof(int) * n);
    int chosenCount = 0;
    int remainCap = capacity;

    int back;
    for (back = n; back >= 1; back--) {
        long withItem = (long) back * rowWidth + remainCap;
        long withoutItem = (long)(back - 1) * rowWidth + remainCap;

        if (dpTable[withItem] != dpTable[withoutItem]) {
            chosenItems[chosenCount] = back - 1;
            chosenCount = chosenCount + 1;
            remainCap = remainCap - weight[back - 1];
        }
    }

    // reverse karo - ascending order chahiye
    int lo = 0;
    int hi = chosenCount - 1;
    while (lo < hi) {
        int swapHold = chosenItems[lo];
        chosenItems[lo] = chosenItems[hi];
        chosenItems[hi] = swapHold;
        lo = lo + 1;
        hi = hi - 1;
    }

    AlgoResult r = create_result(2 + chosenCount);
    r.output[0] = bestVal;
    r.output[1] = chosenCount;

    int outIdx;
    for (outIdx = 0; outIdx < chosenCount; outIdx++) {
        r.output[2 + outIdx] = chosenItems[outIdx];
    }

    r.outputSize = 2 + chosenCount;
    r.steps = opCount;
    r.time_ns = (double)(clkB - clkA) * 1e9 / (double)CLOCKS_PER_SEC;

    int memAmt = sizeof(AlgoResult);
    memAmt = memAmt + (tableCells * sizeof(int));
    r.memory_used = memAmt;

    strcpy(r.big_o, "O(nW)");
    strcpy(r.status, "SUCCESS");

    free(dpTable);
    free(chosenItems);
    return r;
}
