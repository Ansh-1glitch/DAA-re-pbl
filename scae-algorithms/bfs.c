#include "../scae.h"

AlgoResult bfs_traversal(int* adjMatrix, int V, int src) {
    if (V <= 0 || src < 0 || src >= V) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "INVALID_INPUT");
        return r;
    }

    AlgoResult r = create_result(V);
    r.outputSize = 0;
    strcpy(r.big_o, "O(V+E)");

    int *bfsQueue = (int*) malloc(sizeof(int) * V);
    int *visited = (int*) calloc(V, sizeof(int));

    if (bfsQueue == NULL || visited == NULL) {
        if (bfsQueue != NULL) free(bfsQueue);
        if (visited != NULL) free(visited);
        strcpy(r.status, "OOM");
        return r;
    }

    int qHead = 0;
    int qTail = 0;

    clock_t clkA = clock();

    // src se shuru karo
    visited[src] = 1;
    bfsQueue[qTail] = src;
    qTail = qTail + 1;

    while (qHead < qTail) {
        int curNode = bfsQueue[qHead];
        qHead = qHead + 1;

        r.steps = r.steps + 1;
        r.output[r.outputSize] = curNode;
        r.outputSize = r.outputSize + 1;

        int nbr;
        for (nbr = 0; nbr < V; nbr++) {
            int edgeWt = adjMatrix[curNode * V + nbr];
            if (edgeWt > 0 && visited[nbr] == 0) {
                visited[nbr] = 1;
                bfsQueue[qTail] = nbr;
                qTail = qTail + 1;
            }
        }
    }

    clock_t clkB = clock();

    r.time_ns = (double)(clkB - clkA) * 1e9 / (double)CLOCKS_PER_SEC;

    int memAmt = sizeof(AlgoResult);
    memAmt = memAmt + (V * sizeof(int));
    memAmt = memAmt + (2 * V * sizeof(int));
    r.memory_used = memAmt;

    strcpy(r.status, "SUCCESS");

    free(bfsQueue);
    free(visited);
    return r;
}


AlgoResult bfs_shortest_path_hops(int* adjMatrix, int V, int src, int dst) {
    if (V <= 0 || src < 0 || src >= V || dst < 0 || dst >= V) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "INVALID_INPUT");
        return r;
    }

    if (src == dst) {
        // same node - zero hops
        AlgoResult r = create_result(1);
        r.output[0] = src;
        r.outputSize = 1;
        r.steps = 0;
        strcpy(r.status, "SUCCESS");
        strcpy(r.big_o, "O(V+E)");
        return r;
    }

    int *bfsQueue = (int*) malloc(sizeof(int) * V);
    int *hopCount = (int*) malloc(sizeof(int) * V);
    int *cameFrom = (int*) malloc(sizeof(int) * V);

    int nodeInit;
    for (nodeInit = 0; nodeInit < V; nodeInit++) {
        hopCount[nodeInit] = -1;
        cameFrom[nodeInit] = -1;
    }

    int qHead = 0;
    int qTail = 0;
    long opCount = 0;

    clock_t clkA = clock();

    hopCount[src] = 0;
    bfsQueue[qTail] = src;
    qTail = qTail + 1;

    while (qHead < qTail) {
        int curNode = bfsQueue[qHead];
        qHead = qHead + 1;

        int nbr;
        for (nbr = 0; nbr < V; nbr++) {
            if (adjMatrix[curNode * V + nbr] > 0) {
                opCount = opCount + 1;

                if (hopCount[nbr] == -1) {
                    hopCount[nbr] = hopCount[curNode] + 1;
                    cameFrom[nbr] = curNode;
                    bfsQueue[qTail] = nbr;
                    qTail = qTail + 1;
                }
            }
        }
    }

    clock_t clkB = clock();

    AlgoResult r = create_result(V);
    r.steps = opCount;
    r.time_ns = (double)(clkB - clkA) * 1e9 / (double)CLOCKS_PER_SEC;
    strcpy(r.big_o, "O(V+E)");

    int memAmt = sizeof(AlgoResult);
    memAmt = memAmt + (4 * V * sizeof(int));
    r.memory_used = memAmt;

    if (hopCount[dst] == -1) {
        strcpy(r.status, "NOT_REACHABLE");
        r.output[0] = -1;
        r.outputSize = 1;
    }
    else {
        // path reconstruct karo - peeche se aao
        int *revPath = (int*) malloc(sizeof(int) * V);
        int pathLen = 0;
        int curNode = dst;

        while (curNode != -1) {
            revPath[pathLen] = curNode;
            pathLen = pathLen + 1;
            curNode = cameFrom[curNode];
        }

        int fillIdx;
        for (fillIdx = 0; fillIdx < pathLen; fillIdx++) {
            r.output[fillIdx] = revPath[pathLen - 1 - fillIdx];
        }

        r.outputSize = pathLen;
        strcpy(r.status, "SUCCESS");
        free(revPath);
    }

    free(bfsQueue);
    free(hopCount);
    free(cameFrom);
    return r;
}
