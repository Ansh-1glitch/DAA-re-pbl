#include "../scae.h"

static void swapInt(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

// ek tour ka cost calculate karo - agar koi edge nahi hai toh return karo
static void evalTour(int* order, int psz, int* adj, int V,
                     int* bestVal, int* bestRoute) {
    int tot = 0, pi;

    if (adj[0 * V + order[0]] == 0)
        return;
    tot = adj[0 * V + order[0]];

    for (pi = 0; pi < psz - 1; pi++) {
        if (adj[order[pi] * V + order[pi + 1]] == 0)
            return;
        tot += adj[order[pi] * V + order[pi + 1]];
    }

    if (adj[order[psz - 1] * V + 0] == 0)
        return;
    tot += adj[order[psz - 1] * V + 0];

    if (*bestVal == -1 || tot < *bestVal) {
        *bestVal = tot;
        if (bestRoute != NULL) {
            bestRoute[0] = 0;
            for (pi = 0; pi < psz; pi++)
                bestRoute[pi + 1] = order[pi];
            bestRoute[psz + 1] = 0;
        }
    }
}

AlgoResult tsp_brute(int* adjMatrix, int V) {
    int initIdx, routeFill;
    int psz;
    int* order;
    int* hState;
    int* bestRoute;
    int bestVal;
    long stepCount;
    clock_t clkA, clkB;

    if (V <= 0) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "INVALID_INPUT");
        return r;
    }
    if (V > 12) {
        // 12 se zyada? n! bahut bada ho jaata hai
        AlgoResult r = create_result(0);
        strcpy(r.status, "TOO_LARGE");
        strcpy(r.big_o, "O(n!)");
        return r;
    }

    if (V <= 1) {
        AlgoResult r = create_result(1);
        r.output[0] = 0;
        r.outputSize = 1;
        r.steps = 0;
        strcpy(r.big_o, "O(n!)");
        strcpy(r.status, "SUCCESS");
        return r;
    }

    psz       = V - 1;
    order     = (int*)malloc(psz * sizeof(int));
    hState    = (int*)calloc(psz, sizeof(int));
    bestRoute = (int*)malloc((V + 1) * sizeof(int));

    for (initIdx = 0; initIdx < psz; initIdx++)
        order[initIdx] = initIdx + 1;

    bestVal   = -1;
    stepCount = 0;

    clkA = clock();

    // pehli permutation - initial order
    stepCount++;
    evalTour(order, psz, adjMatrix, V, &bestVal, bestRoute);

    // Heap's algorithm - baaki saari permutations generate karo
    int ii = 0;
    while (ii < psz) {
        if (hState[ii] < ii) {
            if (ii % 2 == 0)
                swapInt(&order[0], &order[ii]);
            else
                swapInt(&order[hState[ii]], &order[ii]);

            stepCount++;
            evalTour(order, psz, adjMatrix, V, &bestVal, bestRoute);
            hState[ii]++;
            ii = 0;
        } else {
            hState[ii] = 0;
            ii++;
        }
    }

    clkB = clock();

    AlgoResult r = create_result(V + 1);
    r.output[0] = bestVal;

    if (bestVal >= 0) {
        for (routeFill = 1; routeFill <= V; routeFill++)
            r.output[routeFill] = bestRoute[routeFill];
        strcpy(r.status, "SUCCESS");
    } else {
        r.output[0] = -1;
        strcpy(r.status, "NO_VALID_TOUR");
    }

    r.outputSize  = V + 1;
    r.steps       = stepCount;
    r.time_ns     = (double)(clkB - clkA) * 1e9 / (double)CLOCKS_PER_SEC;
    r.memory_used = sizeof(AlgoResult) + (V + 1 + psz * 2) * sizeof(int);
    strcpy(r.big_o, "O(n!)");

    free(order);
    free(hState);
    free(bestRoute);
    return r;
}
