#include "../scae.h"

AlgoResult floyd_warshall(int* adjMatrix, int V) {
    if (V <= 0) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "INVALID_INPUT");
        return r;
    }
    if (V > 100) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "TOO_LARGE");
        return r;
    }

    int totalCells = V * V;
    AlgoResult r = create_result(totalCells);
    r.outputSize = totalCells;

    int memAmt = sizeof(AlgoResult);
    memAmt = memAmt + (totalCells * sizeof(int));
    r.memory_used = memAmt;

    strcpy(r.big_o, "O(V^3)");

    int infinity = INT_MAX / 2;

    // distance matrix initialize karo
    int row, col;
    for (row = 0; row < V; row++) {
        for (col = 0; col < V; col++) {
            int cellIdx = row * V + col;

            if (row == col) {
                r.output[cellIdx] = 0;  // apne aap tak distance zero
            }
            else if (adjMatrix[cellIdx] != 0) {
                r.output[cellIdx] = adjMatrix[cellIdx];
            }
            else {
                r.output[cellIdx] = infinity;  // koi direct edge nahi
            }
        }
    }

    clock_t clkA = clock();

    // teen nested loops - classic floyd warshall
    int midNode;
    for (midNode = 0; midNode < V; midNode++) {
        for (row = 0; row < V; row++) {
            for (col = 0; col < V; col++) {
                r.steps = r.steps + 1;

                int viaMid = r.output[row * V + midNode] + r.output[midNode * V + col];
                int directPath = r.output[row * V + col];

                if (viaMid < directPath) {
                    r.output[row * V + col] = viaMid;
                }
            }
        }
    }

    clock_t clkB = clock();
    r.time_ns = (double)(clkB - clkA) * 1e9 / (double)CLOCKS_PER_SEC;

    // diagonal check - negative cycle detect karo
    int diagIdx;
    for (diagIdx = 0; diagIdx < V; diagIdx++) {
        if (r.output[diagIdx * V + diagIdx] < 0) {
            strcpy(r.status, "NEGATIVE_CYCLE");
            return r;
        }
    }

    strcpy(r.status, "SUCCESS");
    return r;
}
