#include "../scae.h"

AlgoResult bubble_sort(int* arr, int n) {
    if (n <= 0) {
        AlgoResult res = create_result(0);
        strcpy(res.status, "SUCCESS");
        return res;
    }

    AlgoResult res = create_result(n);

    // pehle copy karo - original array ko mat chhuo yaar
    int copyloop;
    for (copyloop = 0; copyloop < n; copyloop++) {

        res.output[copyloop] = arr[copyloop];
    }

    // printf("DEBUG bubble: copy done, n=%d\n", n);

    clock_t clkBegin = clock();
    int lap;

    int swapHappened = 1;

    for (lap = 0; lap < n - 1 && swapHappened == 1; lap++) {
        swapHappened = 0;
        // ek pass mein bada wala element bubble hokar end pe aa jaata hai

        int spotindex;
        for (spotindex = 0; spotindex < n - 1 - lap; spotindex++) {
            res.steps = res.steps + 1;

            if (res.output[spotindex] > res.output[spotindex + 1]) {

                int tempswap = res.output[spotindex];
                res.output[spotindex] = res.output[spotindex + 1];
                res.output[spotindex + 1] = tempswap;
                swapHappened = 1;
            }
        }

    }

    clock_t clkFinish = clock();

    res.time_ns = (double)(clkFinish - clkBegin) * 1e9 / (double)CLOCKS_PER_SEC;
    res.outputSize = n;
    int memAmt = sizeof(AlgoResult);

    memAmt = memAmt + (n * sizeof(int));
    res.memory_used = memAmt;

    strcpy(res.big_o, "O(n^2)");
    strcpy(res.status, "SUCCESS");
    return res;
}
