#include "../scae.h"

// union-find: root dhundho - path compression ke saath
static int findRoot(int* group, int node) {
    if (group[node] != node) {
        group[node] = findRoot(group, group[node]);
    }
    return group[node];
}

static void mergeSets(int* group, int* rankArr, int nodeA, int nodeB) {
    int rootA = findRoot(group, nodeA);
    int rootB = findRoot(group, nodeB);

    if (rootA == rootB) {
        return;  // already same set mein hain
    }

    if (rankArr[rootA] < rankArr[rootB]) {
        group[rootA] = rootB;
    }
    else if (rankArr[rootA] > rankArr[rootB]) {
        group[rootB] = rootA;
    }
    else {
        group[rootB] = rootA;
        rankArr[rootA] = rankArr[rootA] + 1;
    }
}

AlgoResult kruskal_mst(int* adjMatrix, int V) {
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

    clock_t clkA = clock();

    int maxEdges = V * V;
    int *edgeSrc = (int*) malloc(sizeof(int) * maxEdges);
    int *edgeDst = (int*) malloc(sizeof(int) * maxEdges);
    int *edgeWt  = (int*) malloc(sizeof(int) * maxEdges);

    int edgeTotal = 0;

    // adjacency matrix se undirected edges extract karo
    int srcNode;
    for (srcNode = 0; srcNode < V; srcNode++) {
        int dstNode;
        for (dstNode = srcNode + 1; dstNode < V; dstNode++) {
            int wt = adjMatrix[srcNode * V + dstNode];
            if (wt != 0) {
                edgeSrc[edgeTotal] = srcNode;
                edgeDst[edgeTotal] = dstNode;
                edgeWt[edgeTotal] = wt;
                edgeTotal = edgeTotal + 1;
            }
        }
    }

    // edges ko weight ke hisaab se sort karo - selection sort se
    int outer;
    for (outer = 0; outer < edgeTotal; outer++) {
        int lightestPos = outer;

        int inner;
        for (inner = outer + 1; inner < edgeTotal; inner++) {
            if (edgeWt[inner] < edgeWt[lightestPos]) {
                lightestPos = inner;
            }
        }

        if (lightestPos != outer) {
            int swapA = edgeSrc[outer];
            edgeSrc[outer] = edgeSrc[lightestPos];
            edgeSrc[lightestPos] = swapA;

            int swapB = edgeDst[outer];
            edgeDst[outer] = edgeDst[lightestPos];
            edgeDst[lightestPos] = swapB;

            int swapC = edgeWt[outer];
            edgeWt[outer] = edgeWt[lightestPos];
            edgeWt[lightestPos] = swapC;
        }
    }

    int *group = (int*) malloc(sizeof(int) * V);
    int *rankArr = (int*) malloc(sizeof(int) * V);

    int dsuInit;
    for (dsuInit = 0; dsuInit < V; dsuInit++) {
        group[dsuInit] = dsuInit;
        rankArr[dsuInit] = 0;
    }

    AlgoResult r = create_result((V - 1) * 2);
    int edgesUsed = 0;
    int writePos = 0;
    r.steps = 0;

    // greedy: sabse halki edge lo jo cycle na banaaye
    int edgeScan;
    for (edgeScan = 0; edgeScan < edgeTotal; edgeScan++) {
        r.steps = r.steps + 1;

        int nodeA = edgeSrc[edgeScan];
        int nodeB = edgeDst[edgeScan];

        int rootA = findRoot(group, nodeA);
        int rootB = findRoot(group, nodeB);

        if (rootA != rootB) {
            r.output[writePos] = nodeA;
            writePos = writePos + 1;
            r.output[writePos] = nodeB;
            writePos = writePos + 1;

            mergeSets(group, rankArr, rootA, rootB);
            edgesUsed = edgesUsed + 1;

            if (edgesUsed == V - 1) {
                break;  // MST complete ho gaya
            }
        }
    }

    clock_t clkB = clock();
    r.time_ns = (double)(clkB - clkA) * 1e9 / (double)CLOCKS_PER_SEC;
    strncpy(r.big_o, "O(E log E)", sizeof(r.big_o) - 1);

    if (edgesUsed < V - 1) {
        strncpy(r.status, "DISCONNECTED", sizeof(r.status) - 1);
        r.outputSize = edgesUsed * 2;
    }
    else {
        strncpy(r.status, "SUCCESS", sizeof(r.status) - 1);
        r.outputSize = (V - 1) * 2;
    }

    free(edgeSrc);
    free(edgeDst);
    free(edgeWt);
    free(group);
    free(rankArr);
    return r;
}
