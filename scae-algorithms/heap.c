#include "../scae.h"

// max-heap maintain karne ke liye - rootIdx pe se niche push karo
static void siftDown(int* a, int heapSize, int rootIdx, long* opCount) {
    int biggest = rootIdx;

    int leftChild = 2 * rootIdx + 1;
    int rightChild = 2 * rootIdx + 2;

    *opCount = *opCount + 1;

    if (leftChild < heapSize) {
        if (a[leftChild] > a[biggest]) {
            biggest = leftChild;
        }
    }

    *opCount = *opCount + 1;
    if (rightChild < heapSize) {
        if (a[rightChild] > a[biggest]) {
            biggest = rightChild;
        }
    }

    // agar root sabse bada nahi hai toh swap karo aur recursively fix karo
    if (biggest != rootIdx) {
        int swapTmp = a[rootIdx];

        a[rootIdx] = a[biggest];
        a[biggest] = swapTmp;
        siftDown(a, heapSize, biggest, opCount);
    }
}


AlgoResult heap_sort(int* arr, int n) {
    if (n <= 0) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "SUCCESS");
        return r;
    }

    AlgoResult r = create_result(n);

    // pehle array copy karo
    int copyloop;
    for (copyloop = 0; copyloop < n; copyloop++) {

        r.output[copyloop] = arr[copyloop];
    }

    // printf("DEBUG heap: copied %d elements, starting heapify\n", n);

    clock_t clkA = clock();

    // pehle max-heap banao - bottom up approach
    int startNode = (n / 2) - 1;

    int heavyloop;
    for (heavyloop = startNode; heavyloop >= 0; heavyloop--) {
        siftDown(r.output, n, heavyloop, &r.steps);
    }

    // ab ek ek karke max ko end mein daalo
    int shrinkcounter;
    for (shrinkcounter = n - 1; shrinkcounter > 0; shrinkcounter--) {

        int tempswap = r.output[0];
        r.output[0] = r.output[shrinkcounter];
        r.output[shrinkcounter] = tempswap;

        siftDown(r.output, shrinkcounter, 0, &r.steps);
    }

    clock_t clkB = clock();

    r.time_ns = (double)(clkB - clkA) * 1e9 / (double)CLOCKS_PER_SEC;
    int memAmt = sizeof(AlgoResult);

    memAmt = memAmt + (n * sizeof(int));
    r.memory_used = memAmt;

    r.outputSize = n;
    strcpy(r.big_o, "O(n log n)");
    strcpy(r.status, "SUCCESS");
    return r;
}
