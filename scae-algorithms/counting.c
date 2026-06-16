#include "../scae.h"

AlgoResult counting_sort(int* arr, int n) {
    if (n <= 0) {
        AlgoResult res = create_result(0);
        strcpy(res.status, "SUCCESS");
        return res;
    }

    // range dhundho - kitni badi frequency table chahiye
    int peakVal = arr[0];
    int scanPos;
    for (scanPos = 1; scanPos < n; scanPos++) {
        if (arr[scanPos] > peakVal) {
            peakVal = arr[scanPos];
        }
    }

    if (peakVal > 100000) {
        AlgoResult res = create_result(0);
        strcpy(res.status, "TOO_LARGE");
        strcpy(res.big_o, "O(n+k)");
        return res;
    }

    AlgoResult res = create_result(n);
    strcpy(res.big_o, "O(n+k)");
    res.outputSize = n;

    int rangeSize = peakVal + 1;
    int *freqTable = (int*) calloc(rangeSize, sizeof(int));

    if (freqTable == NULL) {
        strcpy(res.status, "ALLOC_FAILED");
        return res;
    }

    clock_t clkA = clock();

    // frequency count karo
    int fx;
    for (fx = 0; fx < n; fx++) {
        freqTable[arr[fx]] = freqTable[arr[fx]] + 1;
        res.steps = res.steps + 1;
    }

    // cumulative sum banao
    int vx;
    for (vx = 1; vx < rangeSize; vx++) {
        freqTable[vx] = freqTable[vx] + freqTable[vx - 1];
        res.steps = res.steps + 1;
    }

    // output mein sahi jagah daalo - reverse mein stable sorting ke liye
    int revIdx = n - 1;
    while (revIdx >= 0) {
        int curVal = arr[revIdx];
        freqTable[curVal] = freqTable[curVal] - 1;
        res.output[freqTable[curVal]] = curVal;
        res.steps = res.steps + 1;
        revIdx = revIdx - 1;
    }

    clock_t clkB = clock();

    free(freqTable);

    res.time_ns = (double)(clkB - clkA) * 1e9 / (double)CLOCKS_PER_SEC;

    int memAmt = sizeof(AlgoResult);
    memAmt = memAmt + (n * sizeof(int));
    memAmt = memAmt + (rangeSize * sizeof(int));
    res.memory_used = memAmt;

    strcpy(res.status, "SUCCESS");
    return res;
}
