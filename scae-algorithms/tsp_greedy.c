#include "../scae.h"

AlgoResult tsp_greedy(int* adjMatrix, int V) {
    int stepNum, nbSearch;
    int* seen;
    int* route;
    int cur, closest, bestD;
    int tourCost, ok;
    long stepCount;
    clock_t tStart, tEnd;

    if (V <= 0) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "INVALID_INPUT");
        return r;
    }

    if (V <= 1) {
        AlgoResult r = create_result(1);
        r.output[0] = 0;
        r.outputSize = 1;
        r.steps = 0;
        strcpy(r.big_o, "O(n^2)");
        strcpy(r.status, "SUCCESS");
        return r;
    }

    seen  = (int*)calloc(V, sizeof(int));
    route = (int*)malloc((V + 1) * sizeof(int));

    if (seen == NULL || route == NULL) {
        if (seen  != NULL) free(seen);
        if (route != NULL) free(route);
        AlgoResult r = create_result(0);
        strcpy(r.status, "OOM");
        return r;
    }

    route[0]  = 0;
    seen[0]   = 1;
    cur       = 0;
    tourCost  = 0;
    ok        = 1;
    stepCount = 0;

    tStart = clock();

    // greedy: har baar sabse paas wala unvisited node choose karo
    for (stepNum = 1; stepNum < V; stepNum++) {
        closest = -1;
        bestD   = INT_MAX;

        for (nbSearch = 0; nbSearch < V; nbSearch++) {
            stepCount++;
            if (seen[nbSearch] == 0 && adjMatrix[cur * V + nbSearch] > 0) {
                if (adjMatrix[cur * V + nbSearch] < bestD) {
                    bestD   = adjMatrix[cur * V + nbSearch];
                    closest = nbSearch;
                }
            }
        }

        if (closest == -1) {
            ok = 0;
            break;
        }

        route[stepNum]  = closest;
        seen[closest]   = 1;
        tourCost       += bestD;
        cur             = closest;
    }

    // wapas ghar aana bhi zaroori hai - return edge bhi check karo
    if (ok == 1) {
        stepCount++;
        if (adjMatrix[cur * V + 0] == 0) {
            ok = 0;
        } else {
            tourCost += adjMatrix[cur * V + 0];
            route[V]  = 0;
        }
    }

    tEnd = clock();

    AlgoResult r = create_result(V + 1);
    r.steps    = stepCount;
    r.time_ns  = (double)(tEnd - tStart) * 1e9 / (double)CLOCKS_PER_SEC;
    r.memory_used = sizeof(AlgoResult) + (V + 1 + V) * sizeof(int);
    strcpy(r.big_o, "O(n^2)");
    r.outputSize = V + 1;

    if (ok == 0) {
        r.output[0] = -1;
        strcpy(r.status, "NO_HAMILTONIAN_PATH");
    } else {
        r.output[0] = tourCost;
        for (stepNum = 1; stepNum <= V; stepNum++)
            r.output[stepNum] = route[stepNum];
        strcpy(r.status, "SUCCESS");
    }

    free(seen);
    free(route);
    return r;
}
