#include "../scae.h"

AlgoResult bellman_ford(int* adjMatrix, int V, int src, int dst) {
    if (V <= 0 || src < 0 || src >= V || dst < 0 || dst >= V) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "INVALID_INPUT");
        return r;
    }

    AlgoResult r = create_result(V);
    strcpy(r.status, "SUCCESS");
    r.steps = 0;
    strcpy(r.big_o, "O(VE)");

    int maxEdges = V * V;

    int *fromNode = (int*) malloc(sizeof(int) * maxEdges);
    int *toNode   = (int*) malloc(sizeof(int) * maxEdges);
    int *edgeWt   = (int*) malloc(sizeof(int) * maxEdges);

    // adjacency matrix se edge list banao
    int edgeCount = 0;
    int srcRow, dstCol;
    for (srcRow = 0; srcRow < V; srcRow++) {
        for (dstCol = 0; dstCol < V; dstCol++) {
            int wt = adjMatrix[srcRow * V + dstCol];
            if (wt != 0) {
                fromNode[edgeCount] = srcRow;
                toNode[edgeCount] = dstCol;
                edgeWt[edgeCount] = wt;
                edgeCount = edgeCount + 1;
            }
        }
    }

    int *distance = (int*) malloc(sizeof(int) * V);
    int *prevNode = (int*) malloc(sizeof(int) * V);

    int infinity = INT_MAX / 2;

    int nodeInit;
    for (nodeInit = 0; nodeInit < V; nodeInit++) {
        distance[nodeInit] = infinity;
        prevNode[nodeInit] = -1;
    }
    distance[src] = 0;

    int memAmt = sizeof(AlgoResult);
    memAmt = memAmt + (maxEdges * 3 * sizeof(int));
    memAmt = memAmt + (V * 2 * sizeof(int));
    r.memory_used = memAmt;

    clock_t clkA = clock();

    // V-1 rounds mein relax karo sab edges
    int roundNum, edgeIdx;
    for (roundNum = 1; roundNum <= V - 1; roundNum++) {
        for (edgeIdx = 0; edgeIdx < edgeCount; edgeIdx++) {
            int edgeSrc = fromNode[edgeIdx];
            int edgeDst = toNode[edgeIdx];
            int edgeCost = edgeWt[edgeIdx];

            if (distance[edgeSrc] == infinity) {
                continue;
            }

            r.steps = r.steps + 1;

            int newDist = distance[edgeSrc] + edgeCost;
            if (newDist < distance[edgeDst]) {
                distance[edgeDst] = newDist;
                prevNode[edgeDst] = edgeSrc;
            }
        }
    }

    // ek aur round - agar distance ab bhi ghatta hai toh negative cycle hai
    int hasNegCycle = 0;
    for (edgeIdx = 0; edgeIdx < edgeCount; edgeIdx++) {
        int edgeSrc = fromNode[edgeIdx];
        int edgeDst = toNode[edgeIdx];
        int edgeCost = edgeWt[edgeIdx];
        if (distance[edgeSrc] != infinity) {
            if (distance[edgeSrc] + edgeCost < distance[edgeDst]) {
                hasNegCycle = 1;
                break;
            }
        }
    }

    clock_t clkB = clock();
    r.time_ns = (double)(clkB - clkA) * 1e9 / (double)CLOCKS_PER_SEC;

    if (hasNegCycle == 1) {
        strcpy(r.status, "NEGATIVE_CYCLE");
        r.output[0] = -1;
        r.outputSize = 1;
    }
    else if (distance[dst] == infinity) {
        strcpy(r.status, "NOT_REACHABLE");
        r.output[0] = -1;
        r.outputSize = 1;
    }
    else {
        // path reconstruct karo - reverse mein chahiye toh ulta karo
        int *tempPath = (int*) malloc(sizeof(int) * V);
        int pathLen = 0;
        int curNode = dst;

        while (curNode != -1) {
            tempPath[pathLen] = curNode;
            pathLen = pathLen + 1;
            curNode = prevNode[curNode];
        }

        r.outputSize = pathLen;

        int pathIdx;
        for (pathIdx = 0; pathIdx < pathLen; pathIdx++) {
            r.output[pathIdx] = tempPath[pathLen - 1 - pathIdx];
        }

        free(tempPath);
    }

    free(fromNode);
    free(toNode);
    free(edgeWt);
    free(distance);
    free(prevNode);

    return r;
}
