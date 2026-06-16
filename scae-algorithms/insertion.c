#include "../scae.h"

AlgoResult insertion_sort(int* arr, int n) {
    if (n <= 0) {
        AlgoResult res = create_result(0);
        strcpy(res.status, "SUCCESS");
        return res;
    }

    AlgoResult res = create_result(n);

    // copy array - original ko mat chhuo
    int fillPos;
    for (fillPos = 0; fillPos < n; fillPos++) {
        res.output[fillPos] = arr[fillPos];
    }

    clock_t clkS = clock();

    // cards ki tarah sort karo - ek ek uthao aur sahi jagah daalo
    int outerRun;
    for (outerRun = 1; outerRun < n; outerRun++) {
        int cardVal = res.output[outerRun];
        int backIdx = outerRun - 1;
        int wasPlaced = 0;

        while (backIdx >= 0 && wasPlaced == 0) {
            res.steps = res.steps + 1;

            if (res.output[backIdx] > cardVal) {
                res.output[backIdx + 1] = res.output[backIdx];
                backIdx = backIdx - 1;
            }
            else {
                wasPlaced = 1;
            }
        }

        res.output[backIdx + 1] = cardVal;
    }

    clock_t clkE = clock();

    res.time_ns = (double)(clkE - clkS) * 1e9 / (double)CLOCKS_PER_SEC;
    res.outputSize = n;

    int memAmt = sizeof(AlgoResult);
    memAmt = memAmt + (n * sizeof(int));
    res.memory_used = memAmt;

    strcpy(res.big_o, "O(n^2)");
    strcpy(res.status, "SUCCESS");
    return res;
}
