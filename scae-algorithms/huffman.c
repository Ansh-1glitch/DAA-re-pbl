#include "../scae.h"

typedef struct {
    int freq;
    int char_idx;
    int left;
    int right;
} HuffNode;

static void swapHeapIdx(int* heap, int posA, int posB) {
    int hold = heap[posA];
    heap[posA] = heap[posB];
    heap[posB] = hold;
}


static void bubbleDown(int* heap, int heapSize, int startPos, HuffNode* pool) {
    int curPos = startPos;

    while (1) {
        int best = curPos;
        int leftKid = 2 * curPos + 1;

        int rightKid = 2 * curPos + 2;

        if (leftKid < heapSize) {
            if (pool[heap[leftKid]].freq < pool[heap[best]].freq) {
                best = leftKid;
            }
        }
        if (rightKid < heapSize) {
            if (pool[heap[rightKid]].freq < pool[heap[best]].freq) {
                best = rightKid;
            }
        }

        if (best == curPos) {
            break;  // sahi jagah par hai
        }

        swapHeapIdx(heap, curPos, best);
        curPos = best;
    }
}

static void bubbleUp(int* heap, int startPos, HuffNode* pool) {
    int curPos = startPos;

    while (curPos > 0) {

        int parentPos = (curPos - 1) / 2;
        if (pool[heap[parentPos]].freq > pool[heap[curPos]].freq) {
            swapHeapIdx(heap, parentPos, curPos);
            curPos = parentPos;
        }
        else {
            break;
        }
    }
}


static int popMin(int* heap, int* heapSize, HuffNode* pool) {
    int topNode = heap[0];

    *heapSize = *heapSize - 1;
    heap[0] = heap[*heapSize];
    bubbleDown(heap, *heapSize, 0, pool);

    return topNode;
}

static void pushNode(int* heap, int* heapSize, int nodeIdx, HuffNode* pool) {
    heap[*heapSize] = nodeIdx;
    bubbleUp(heap, *heapSize, pool);

    *heapSize = *heapSize + 1;
}

// tree traverse karke har leaf ki depth measure karo
static void measureDepth(HuffNode* pool, int nodeIdx, int curDepth, int* lengths) {
    if (pool[nodeIdx].char_idx >= 0) {
        lengths[pool[nodeIdx].char_idx] = curDepth;
        return;
    }

    if (pool[nodeIdx].left >= 0) {
        measureDepth(pool, pool[nodeIdx].left, curDepth + 1, lengths);
    }
    if (pool[nodeIdx].right >= 0) {
        measureDepth(pool, pool[nodeIdx].right, curDepth + 1, lengths);
    }
}


AlgoResult huffman_encode(int* freq, int n) {
    if (n <= 0) {
        AlgoResult algoresult = create_result(0);
        strcpy(algoresult.status, "INVALID_INPUT");
        return algoresult;
    }

    if (n == 1) {
        // sirf ek character hai - 1 bit kafi hai
        AlgoResult algoresult = create_result(2);

        algoresult.output[0] = 1;
        algoresult.output[1] = freq[0];
        algoresult.outputSize = 2;
        algoresult.steps = 0;
        strcpy(algoresult.big_o, "O(n log n)");
        strcpy(algoresult.status, "SUCCESS");
        return algoresult;
    }

    HuffNode *nodePool = (HuffNode*) malloc(sizeof(HuffNode) * 2 * n);
    int *heapArr = (int*) malloc(sizeof(int) * 2 * n);

    int *lenArr = (int*) calloc(n, sizeof(int));

    if (nodePool == NULL || heapArr == NULL || lenArr == NULL) {
        if (nodePool != NULL) free(nodePool);
        if (heapArr != NULL) free(heapArr);
        if (lenArr != NULL) free(lenArr);

        AlgoResult algoresult = create_result(0);
        strcpy(algoresult.status, "OOM");
        return algoresult;
    }

    int poolUsed = 0;

    int heapUsed = 0;
    clock_t clkA = clock();

    // pehle sab characters ko leaf nodes banao
    int leafIdx;
    for (leafIdx = 0; leafIdx < n; leafIdx++) {
        nodePool[poolUsed].freq = freq[leafIdx];
        nodePool[poolUsed].char_idx = leafIdx;

        nodePool[poolUsed].left = -1;
        nodePool[poolUsed].right = -1;
        pushNode(heapArr, &heapUsed, poolUsed, nodePool);
        poolUsed = poolUsed + 1;
    }

    // printf("DEBUG huffman: %d leaf nodes ready\n", n);

    long mergeOps = 0;

    // do sabse kam frequency wale nodes merge karte jao
    while (heapUsed > 1) {

        int firstMin = popMin(heapArr, &heapUsed, nodePool);
        mergeOps = mergeOps + 1;
        int secondMin = popMin(heapArr, &heapUsed, nodePool);
        mergeOps = mergeOps + 1;

        nodePool[poolUsed].freq = nodePool[firstMin].freq + nodePool[secondMin].freq;
        nodePool[poolUsed].char_idx = -1;
        nodePool[poolUsed].left = firstMin;
        nodePool[poolUsed].right = secondMin;

        pushNode(heapArr, &heapUsed, poolUsed, nodePool);
        mergeOps = mergeOps + 1;
        poolUsed = poolUsed + 1;
    }

    clock_t clkB = clock();

    int treeRoot = heapArr[0];
    measureDepth(nodePool, treeRoot, 0, lenArr);

    AlgoResult algoresult = create_result(n + 1);

    int totalbits = 0;

    int outputfill;
    for (outputfill = 0; outputfill < n; outputfill++) {
        algoresult.output[outputfill] = lenArr[outputfill];

        totalbits = totalbits + (freq[outputfill] * lenArr[outputfill]);
    }

    algoresult.output[n] = totalbits;
    algoresult.outputSize = n + 1;
    algoresult.steps = mergeOps;

    algoresult.time_ns = (double)(clkB - clkA) * 1e9 / (double)CLOCKS_PER_SEC;
    int memAmt = sizeof(AlgoResult);
    memAmt = memAmt + (2 * n * sizeof(HuffNode));
    memAmt = memAmt + (2 * n * sizeof(int));
    algoresult.memory_used = memAmt;

    strcpy(algoresult.big_o, "O(n log n)");
    strcpy(algoresult.status, "SUCCESS");

    free(nodePool);
    free(heapArr);
    free(lenArr);
    return algoresult;
}
