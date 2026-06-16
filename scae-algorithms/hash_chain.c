#include "../scae.h"

static int* makeChainTable(int* keys, int n, int tableSize, long* collisionCount) {
    long totalSlots = (long) tableSize * n;

    int *table = (int*) malloc(sizeof(int) * totalSlots);

    // sab slots ko -1 se initialize karo - empty hai matlab
    long slotIdx;
    for (slotIdx = 0; slotIdx < totalSlots; slotIdx++) {
        table[slotIdx] = -1;
    }

    *collisionCount = 0;
    int keyNum;

    for (keyNum = 0; keyNum < n; keyNum++) {
        int bucketHome = keys[keyNum] % tableSize;
        if (bucketHome < 0) {
            bucketHome = bucketHome + tableSize;  // negative mod fix karo
        }

        int chainPos = 0;

        while (chainPos < n && table[(long) bucketHome * n + chainPos] != -1) {
            chainPos = chainPos + 1;
        }

        // agar pehle se kuch hai us bucket mein toh collision hai
        if (chainPos > 0) {
            *collisionCount = *collisionCount + 1;
        }

        if (chainPos < n) {
            table[(long) bucketHome * n + chainPos] = keys[keyNum];
        }
    }

    return table;
}


AlgoResult hash_chain_build(int* keys, int n, int table_size) {
    if (n <= 0 || table_size <= 0) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "INVALID_INPUT");
        return r;
    }

    if (table_size > 10000) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "TOO_LARGE");
        return r;
    }

    long collisionTotal = 0;
    clock_t clkA = clock();

    int *rawTable = makeChainTable(keys, n, table_size, &collisionTotal);
    clock_t clkB = clock();

    long totalSlots = (long) table_size * n;

    AlgoResult r = create_result((int) totalSlots);

    // printf("DEBUG hash_build: totalSlots=%ld, collisions=%ld\n", totalSlots, collisionTotal);

    // table data output mein copy karo - ek ek slot
    long copyloop;
    for (copyloop = 0; copyloop < totalSlots; copyloop++) {

        int copyvalue = rawTable[copyloop];  // pehle variable mein lo
        r.output[copyloop] = copyvalue;
    }

    r.outputSize = (int) totalSlots;

    r.steps = collisionTotal;
    r.time_ns = (double)(clkB - clkA) * 1e9 / (double)CLOCKS_PER_SEC;
    int memAmt = sizeof(AlgoResult);
    memAmt = memAmt + (totalSlots * sizeof(int));

    r.memory_used = memAmt;
    strcpy(r.big_o, "O(n)");
    strcpy(r.status, "SUCCESS");

    free(rawTable);
    return r;
}

AlgoResult hash_chain_search(int* keys, int n, int table_size, int search_key) {
    if (n <= 0 || table_size <= 0) {
        AlgoResult r = create_result(2);
        strcpy(r.status, "INVALID_INPUT");
        return r;
    }
    if (table_size > 10000) {
        AlgoResult r = create_result(2);
        strcpy(r.status, "TOO_LARGE");
        return r;
    }

    long dummyCnt = 0;

    int *rawTable = makeChainTable(keys, n, table_size, &dummyCnt);

    // key ka bucket calculate karo
    int bucketNum = search_key % table_size;
    if (bucketNum < 0) {
        bucketNum = bucketNum + table_size;
    }

    clock_t clkA = clock();
    long probeCount = 0;

    int chainHit = -1;
    int scanSlot;

    for (scanSlot = 0; scanSlot < n; scanSlot++) {
        probeCount = probeCount + 1;

        int slotVal = rawTable[(long) bucketNum * n + scanSlot];
        if (slotVal == -1) {
            break;  // chain khatam ho gayi - nahi mila
        }

        if (slotVal == search_key) {
            chainHit = scanSlot;
            break;
        }
    }

    clock_t clkB = clock();

    AlgoResult r = create_result(2);
    r.steps = probeCount;

    r.time_ns = (double)(clkB - clkA) * 1e9 / (double)CLOCKS_PER_SEC;
    int memAmt = sizeof(AlgoResult);
    memAmt = memAmt + ((long) table_size * n * sizeof(int));
    r.memory_used = memAmt;

    strcpy(r.big_o, "O(1)");
    r.outputSize = 2;

    if (chainHit >= 0) {
        // mila! bucket aur position store karo
        int bucketmili = bucketNum;

        int chainslotmila = chainHit;
        r.output[0] = bucketmili;
        r.output[1] = chainslotmila;
        strcpy(r.status, "FOUND");
    }
    else {
        // nahi mila yaar - dono -1 karo
        int bucketchuti = -1;

        int positionchuti = -1;
        r.output[0] = bucketchuti;
        r.output[1] = positionchuti;
        strcpy(r.status, "NOT_FOUND");
    }

    // printf("DEBUG hash_search: key=%d bucket=%d hit=%d\n", search_key, bucketNum, chainHit);

    free(rawTable);
    return r;
}
