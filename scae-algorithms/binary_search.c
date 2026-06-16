#include "../scae.h"

AlgoResult binary_search_iterative(int* arr, int n, int key) {

    AlgoResult res = create_result(1);
    strcpy(res.big_o, "O(log n)");
    res.outputSize = 1;

    int lo = 0;
    int hi = n - 1;
    int matchFound = 0;

    clock_t clkA = clock();

    while (lo <= hi) {
        int midPt = lo + (hi - lo) / 2;  // ye wala better hai, overflow nahi aata
        res.steps = res.steps + 1;

        if (arr[midPt] == key) {
            res.output[0] = midPt;
            matchFound = 1;
            break;
        }

        if (key > arr[midPt]) {
            lo = midPt + 1;
        }
        else {
            hi = midPt - 1;
        }
    }

    clock_t clkB = clock();

    if (matchFound == 1) {
        strcpy(res.status, "FOUND");
    }
    else {
        res.output[0] = -1;
        strcpy(res.status, "NOT_FOUND");
    }

    res.time_ns = (double)(clkB - clkA) * 1e9 / (double)CLOCKS_PER_SEC;

    int memAmt = sizeof(AlgoResult);
    memAmt = memAmt + sizeof(int);
    res.memory_used = memAmt;

    return res;
}


// recursive helper - bolta hai baar baar apne aap ko
static int searchRecursiveHelper(int* arr, int lowIdx, int highIdx, int key, long* stepCounter) {
    if (lowIdx > highIdx) {
        return -1;
    }

    int midIdx = lowIdx + (highIdx - lowIdx) / 2;
    *stepCounter = *stepCounter + 1;

    if (arr[midIdx] == key) {
        return midIdx;
    }

    if (key < arr[midIdx]) {
        return searchRecursiveHelper(arr, lowIdx, midIdx - 1, key, stepCounter);
    }
    else {
        return searchRecursiveHelper(arr, midIdx + 1, highIdx, key, stepCounter);
    }
}

AlgoResult binary_search_recursive(int* arr, int n, int key) {

    AlgoResult res = create_result(1);
    strcpy(res.big_o, "O(log n)");
    res.outputSize = 1;

    clock_t clkA = clock();
    int foundIdx = searchRecursiveHelper(arr, 0, n - 1, key, &res.steps);
    clock_t clkB = clock();

    res.time_ns = (double)(clkB - clkA) * 1e9 / (double)CLOCKS_PER_SEC;

    int memAmt = sizeof(AlgoResult);
    memAmt = memAmt + sizeof(int);
    res.memory_used = memAmt;

    if (foundIdx == -1) {
        res.output[0] = -1;
        strcpy(res.status, "NOT_FOUND");
    }
    else {
        res.output[0] = foundIdx;
        strcpy(res.status, "FOUND");
    }

    return res;
}
