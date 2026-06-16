#include "../scae.h"
#include <limits.h>

AlgoResult matrix_chain_order(int* dims, int n) {
    int si, ei, sp, chainLen, x, cost;
    int* memo;
    long ops;
    clock_t clk0, clk1;

    if (n <= 0) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "INVALID_INPUT");
        return r;
    }
    if (n > 50) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "TOO_LARGE");
        strcpy(r.big_o, "O(n^3)");
        return r;
    }

    if (n == 1) {
        AlgoResult r = create_result(2);
        r.output[0] = 0;
        r.output[1] = 0;
        r.outputSize = 2;
        r.steps = 0;
        strcpy(r.big_o, "O(n^3)");
        strcpy(r.status, "SUCCESS");
        return r;
    }

    memo = (int*)calloc(n * n, sizeof(int));
    if (memo == NULL) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "OOM");
        return r;
    }

    // INT_MAX/2 isliye taaki addition pe overflow na aaye
    for (si = 0; si < n; si++)
        for (ei = si + 1; ei < n; ei++)
            memo[si * n + ei] = INT_MAX / 2;

    clk0 = clock();
    ops  = 0;

    // chain length 2 se n tak try karo
    for (chainLen = 2; chainLen <= n; chainLen++) {
        for (si = 0; si <= n - chainLen; si++) {
            ei = si + chainLen - 1;

            for (sp = si; sp < ei; sp++) {
                ops++;
                cost = memo[si * n + sp] + memo[(sp + 1) * n + ei]
                       + dims[si] * dims[sp + 1] * dims[ei + 1];
                if (cost < memo[si * n + ei])
                    memo[si * n + ei] = cost;
            }
        }
    }

    clk1 = clock();

    AlgoResult r = create_result(1 + n * n);
    r.output[0] = memo[0 * n + (n - 1)];

    for (x = 0; x < n * n; x++)
        r.output[1 + x] = memo[x];

    r.outputSize  = 1 + n * n;
    r.steps       = ops;
    r.time_ns     = (double)(clk1 - clk0) * 1e9 / (double)CLOCKS_PER_SEC;
    r.memory_used = sizeof(AlgoResult) + n * n * sizeof(int);
    strcpy(r.big_o, "O(n^3)");
    strcpy(r.status, "SUCCESS");

    free(memo);
    return r;
}
