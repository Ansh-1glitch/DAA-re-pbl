#include "../scae.h"

AlgoResult dfs_traversal(int* adjMatrix, int V, int src) {
    if (V <= 0 || src < 0 || src >= V) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "INVALID_INPUT");
        return r;
    }

    AlgoResult r = create_result(V);
    r.outputSize = 0;
    strcpy(r.big_o, "O(V+E)");

    int *myStack = (int*) malloc(sizeof(int) * V);
    int *visited = (int*) calloc(V, sizeof(int));

    int stackTop = -1;

    clock_t clkA = clock();

    stackTop = stackTop + 1;
    myStack[stackTop] = src;

    while (stackTop >= 0) {
        int curNode = myStack[stackTop];
        stackTop = stackTop - 1;
        r.steps = r.steps + 1;

        if (visited[curNode] == 0) {
            visited[curNode] = 1;
            r.output[r.outputSize] = curNode;
            r.outputSize = r.outputSize + 1;

            // reverse order mein push karo taaki order sahi rahe
            int nbr = V - 1;
            while (nbr >= 0) {
                if (adjMatrix[curNode * V + nbr] > 0 && visited[nbr] == 0) {
                    stackTop = stackTop + 1;
                    myStack[stackTop] = nbr;
                }
                nbr = nbr - 1;
            }
        }
    }

    clock_t clkB = clock();
    r.time_ns = (double)(clkB - clkA) * 1e9 / (double)CLOCKS_PER_SEC;

    int memAmt = sizeof(AlgoResult);
    memAmt = memAmt + (3 * V * sizeof(int));
    r.memory_used = memAmt;

    strcpy(r.status, "SUCCESS");

    free(myStack);
    free(visited);
    return r;
}


// cycle detection ke liye DFS - state 0=unvisited, 1=in-progress, 2=done
static int cycleDFS(int* adjMatrix, int V, int curNode, int* state, long* opCount) {
    state[curNode] = 1;
    *opCount = *opCount + 1;

    int nbr;
    for (nbr = 0; nbr < V; nbr++) {
        if (adjMatrix[curNode * V + nbr] > 0) {
            if (state[nbr] == 1) {
                return 1;  // back edge mila - cycle hai
            }
            if (state[nbr] == 0) {
                int detected = cycleDFS(adjMatrix, V, nbr, state, opCount);
                if (detected == 1) {
                    return 1;
                }
            }
        }
    }

    state[curNode] = 2;
    return 0;
}

AlgoResult has_cycle(int* adjMatrix, int V) {
    if (V <= 0) {
        AlgoResult r = create_result(1);
        r.output[0] = 0;
        r.outputSize = 1;
        strcpy(r.status, "NO_CYCLE");
        return r;
    }

    AlgoResult r = create_result(1);
    strcpy(r.big_o, "O(V+E)");

    int *state = (int*) calloc(V, sizeof(int));
    long opCount = 0;
    int cycleFound = 0;

    clock_t clkA = clock();

    int nodeCheck;
    for (nodeCheck = 0; nodeCheck < V; nodeCheck++) {
        if (state[nodeCheck] == 0) {
            int detected = cycleDFS(adjMatrix, V, nodeCheck, state, &opCount);
            if (detected == 1) {
                cycleFound = 1;
                break;
            }
        }
    }

    clock_t clkB = clock();
    r.time_ns = (double)(clkB - clkA) * 1e9 / (double)CLOCKS_PER_SEC;
    r.steps = opCount;

    int memAmt = sizeof(AlgoResult);
    memAmt = memAmt + (V * sizeof(int));
    r.memory_used = memAmt;

    if (cycleFound == 1) {
        r.output[0] = 1;
        strcpy(r.status, "CYCLE_FOUND");
    }
    else {
        r.output[0] = 0;
        strcpy(r.status, "NO_CYCLE");
    }
    r.outputSize = 1;

    free(state);
    return r;
}


static void visitComponent(int* adjMatrix, int V, int curNode, int* state, long* opCount) {
    state[curNode] = 1;
    *opCount = *opCount + 1;

    int nbr;
    for (nbr = 0; nbr < V; nbr++) {
        if (adjMatrix[curNode * V + nbr] > 0 && state[nbr] == 0) {
            visitComponent(adjMatrix, V, nbr, state, opCount);
        }
    }
}

AlgoResult count_components(int* adjMatrix, int V) {
    if (V <= 0) {
        AlgoResult r = create_result(1);
        r.output[0] = 0;
        r.outputSize = 1;
        strcpy(r.status, "SUCCESS");
        return r;
    }

    AlgoResult r = create_result(1);
    strcpy(r.big_o, "O(V+E)");

    int *state = (int*) calloc(V, sizeof(int));
    long opCount = 0;
    int groupCount = 0;

    clock_t clkA = clock();

    // har unvisited node se naya component shuru hota hai
    int nodeCheck;
    for (nodeCheck = 0; nodeCheck < V; nodeCheck++) {
        if (state[nodeCheck] == 0) {
            groupCount = groupCount + 1;
            visitComponent(adjMatrix, V, nodeCheck, state, &opCount);
        }
    }

    clock_t clkB = clock();
    r.time_ns = (double)(clkB - clkA) * 1e9 / (double)CLOCKS_PER_SEC;
    r.steps = opCount;

    int memAmt = sizeof(AlgoResult);
    memAmt = memAmt + (V * sizeof(int));
    r.memory_used = memAmt;

    r.output[0] = groupCount;
    r.outputSize = 1;
    strcpy(r.status, "SUCCESS");

    free(state);
    return r;
}
