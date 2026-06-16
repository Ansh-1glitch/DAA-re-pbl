#include "../scae.h"

// ye recursive helper hai - disk ko src se dst pe move karo, via aux
static void moveDisks(int disk, int src, int dst, int aux,
                      int* output, int* writePos, long* steps) {
    if (disk <= 0)
        return;

    // pehle upar wale n-1 disks hatao - aux pe rakh do
    moveDisks(disk - 1, src, aux, dst, output, writePos, steps);

    output[*writePos]     = src;
    output[*writePos + 1] = dst;
    *writePos = *writePos + 2;
    (*steps)++;

    // ab wapas n-1 disks ko aux se dst pe lao
    moveDisks(disk - 1, aux, dst, src, output, writePos, steps);
}

AlgoResult tower_hanoi(int n) {
    int nmoves, writePos;
    clock_t clkS, clkE;

    if (n <= 0) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "SUCCESS");
        strcpy(r.big_o, "O(2^n)");
        r.steps = 0;
        return r;
    }

    // 2^20 = ~1M moves, usse zyada memory bhi bahut zyada lagegi
    if (n > 20) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "TOO_LARGE");
        strcpy(r.big_o, "O(2^n)");
        r.steps = 0;
        return r;
    }

    nmoves = (1 << n) - 1;  // 2^n - 1 moves always

    AlgoResult r = create_result(nmoves * 2);
    r.outputSize = nmoves * 2;
    strcpy(r.big_o, "O(2^n)");

    clkS = clock();
    writePos = 0;
    moveDisks(n, 0, 2, 1, r.output, &writePos, &r.steps);
    clkE = clock();

    r.time_ns     = (double)(clkE - clkS) * 1e9 / (double)CLOCKS_PER_SEC;
    r.memory_used = sizeof(AlgoResult) + nmoves * 2 * sizeof(int);
    strcpy(r.status, "SUCCESS");
    return r;
}
