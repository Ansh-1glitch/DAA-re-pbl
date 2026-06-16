#include "../scae.h"

AlgoResult dijkstra(int* adjMatrix, int V, int src, int dst) {
    if (V <= 0 || src < 0 || src >= V || dst < 0 || dst >= V) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "INVALID_INPUT");
        return r;
    }

    AlgoResult r = create_result(V);
    strcpy(r.status, "SUCCESS");
    r.steps = 0;
    strcpy(r.big_o, "O(V^2)");

    int *bestDist = (int*) malloc(sizeof(int) * V);
    int *done = (int*) malloc(sizeof(int) * V);
    int *cameFrom = (int*) malloc(sizeof(int) * V);

    int infinity = INT_MAX / 2;

    // sab nodes ko infinity se shuru karo
    int nodeInit;
    for (nodeInit = 0; nodeInit < V; nodeInit++) {
        bestDist[nodeInit] = infinity;
        done[nodeInit] = 0;
        cameFrom[nodeInit] = -1;
    }
    bestDist[src] = 0;

    int memAmt = sizeof(AlgoResult);
    memAmt = memAmt + (V * sizeof(int) * 3);
    r.memory_used = memAmt;

    clock_t clkA = clock();

    int passNum;
    for (passNum = 0; passNum < V; passNum++) {
        // sabse kam distance wala unfinished node dhundho
        int pickedNode = -1;
        int smallest = infinity;

        int scanNode;
        for (scanNode = 0; scanNode < V; scanNode++) {
            if (done[scanNode] == 0) {
                if (bestDist[scanNode] <= smallest) {
                    smallest = bestDist[scanNode];
                    pickedNode = scanNode;
                }
            }
        }

        if (pickedNode == -1) {
            break;
        }
        if (bestDist[pickedNode] == infinity) {
            break;  // baaki sab unreachable hain
        }

        done[pickedNode] = 1;

        int nbr;
        for (nbr = 0; nbr < V; nbr++) {
            int edgeW = adjMatrix[pickedNode * V + nbr];

            if (edgeW > 0 && done[nbr] == 0) {
                r.steps = r.steps + 1;

                int candidate = bestDist[pickedNode] + edgeW;
                if (candidate < bestDist[nbr]) {
                    bestDist[nbr] = candidate;
                    cameFrom[nbr] = pickedNode;
                }
            }
        }
    }

    clock_t clkB = clock();
    r.time_ns = (double)(clkB - clkA) * 1e9 / (double)CLOCKS_PER_SEC;

    if (bestDist[dst] == infinity) {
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

        r.outputSize = pathLen;

        int pathFill;
        for (pathFill = 0; pathFill < pathLen; pathFill++) {
            r.output[pathFill] = revPath[pathLen - 1 - pathFill];
        }

        free(revPath);
    }

    free(bestDist);
    free(done);
    free(cameFrom);
    return r;
}
