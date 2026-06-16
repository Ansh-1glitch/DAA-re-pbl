#include "../scae.h"

AlgoResult prim_mst(int* adjMatrix, int V) {
    int nodeIdx, neighbor;
    int* dist;
    int* inTree;
    int* par;
    int minD, picked;
    int eidx, broken, cnt;
    int wt;
    clock_t ta, tb;

    if (V <= 0) {
        AlgoResult r = create_result(0);
        strncpy(r.status, "INVALID_INPUT", sizeof(r.status) - 1);
        return r;
    }
    if (V == 1) {
        AlgoResult r = create_result(0);
        strncpy(r.status, "SUCCESS", sizeof(r.status) - 1);
        r.outputSize = 0;
        return r;
    }

    AlgoResult r = create_result((V - 1) * 2);

    dist   = (int*)malloc(V * sizeof(int));
    inTree = (int*)malloc(V * sizeof(int));
    par    = (int*)malloc(V * sizeof(int));

    // sab nodes ko infinity se shuru karo
    for (nodeIdx = 0; nodeIdx < V; nodeIdx++) {
        dist[nodeIdx]   = INT_MAX / 2;
        inTree[nodeIdx] = 0;
        par[nodeIdx]    = -1;
    }

    dist[0] = 0;
    r.steps = 0;

    ta = clock();

    for (nodeIdx = 0; nodeIdx < V; nodeIdx++) {
        minD   = INT_MAX / 2;
        picked = -1;

        // sabse kam distance wala unvisited node dhundho
        for (neighbor = 0; neighbor < V; neighbor++) {
            if (inTree[neighbor] == 0 && dist[neighbor] < minD) {
                minD   = dist[neighbor];
                picked = neighbor;
            }
        }

        // agar sab nodes unreachable hain toh ruk jao - graph disconnected hai
        if (minD == INT_MAX / 2)
            break;

        inTree[picked] = 1;

        for (neighbor = 0; neighbor < V; neighbor++) {
            wt = adjMatrix[picked * V + neighbor];
            if (wt > 0 && inTree[neighbor] == 0 && wt < dist[neighbor]) {
                dist[neighbor] = wt;
                par[neighbor]  = picked;
                r.steps++;
            }
        }
    }

    tb = clock();
    r.time_ns = (double)(tb - ta) * 1e9 / (double)CLOCKS_PER_SEC;
    strncpy(r.big_o, "O(V^2)", sizeof(r.big_o) - 1);

    broken = 0;
    for (nodeIdx = 0; nodeIdx < V; nodeIdx++) {
        if (inTree[nodeIdx] == 0) {
            broken = 1;
            break;
        }
    }

    eidx = 0;
    cnt  = 0;
    for (neighbor = 1; neighbor < V; neighbor++) {
        if (par[neighbor] != -1) {
            r.output[eidx] = par[neighbor];
            eidx++;
            r.output[eidx] = neighbor;
            eidx++;
            cnt++;
        }
    }

    if (broken) {
        strncpy(r.status, "DISCONNECTED", sizeof(r.status) - 1);
        r.outputSize = cnt * 2;
    }
    else {
        strncpy(r.status, "SUCCESS", sizeof(r.status) - 1);
        r.outputSize = (V - 1) * 2;
    }

    free(dist);
    free(inTree);
    free(par);
    return r;
}
