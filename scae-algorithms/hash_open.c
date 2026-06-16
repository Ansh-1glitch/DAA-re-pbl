#include "../scae.h"

static int* makeOpenTable(int* keys, int n, int slotCount,
                           long* probeCounter, int* fullFlag) {
    int *table = (int*) malloc(sizeof(int) * slotCount);

    // sab -1 se bharo - empty slot marker
    int initSlot;
    for (initSlot = 0; initSlot < slotCount; initSlot++) {
        table[initSlot] = -1;
    }

    *probeCounter = 0;
    *fullFlag = 0;

    int keyNum;
    for (keyNum = 0; keyNum < n; keyNum++) {
        int homeSlot = keys[keyNum] % slotCount;
        if (homeSlot < 0) {
            homeSlot = homeSlot + slotCount;  // negative modulo fix
        }

        int placedOk = 0;

        // linear probing - aage badhte jao jab tak khali slot na mile
        int step;
        for (step = 0; step < slotCount; step++) {
            *probeCounter = *probeCounter + 1;

            int checkSlot = (homeSlot + step) % slotCount;
            if (table[checkSlot] == -1) {
                table[checkSlot] = keys[keyNum];
                placedOk = 1;
                break;
            }
        }

        if (placedOk == 0) {
            *fullFlag = 1;
            break;
        }
    }

    return table;
}

AlgoResult hash_open_build(int* keys, int n, int table_size) {
    if (n <= 0 || table_size <= 0) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "INVALID_INPUT");
        return r;
    }
    if (n > table_size) {
        // zyada elements hai slots se - fit nahi honge
        AlgoResult r = create_result(0);
        strcpy(r.status, "TABLE_OVERFLOW");
        strcpy(r.big_o, "O(n)");
        return r;
    }

    long probeTotal = 0;
    int wasFull = 0;

    clock_t clkA = clock();
    int *builtArr = makeOpenTable(keys, n, table_size, &probeTotal, &wasFull);
    clock_t clkB = clock();

    if (builtArr == NULL) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "OOM");
        return r;
    }

    AlgoResult r = create_result(table_size);

    int slotDump;
    for (slotDump = 0; slotDump < table_size; slotDump++) {
        r.output[slotDump] = builtArr[slotDump];
    }

    r.outputSize = table_size;
    r.steps = probeTotal;
    r.time_ns = (double)(clkB - clkA) * 1e9 / (double)CLOCKS_PER_SEC;

    int memAmt = sizeof(AlgoResult);
    memAmt = memAmt + (table_size * sizeof(int));
    r.memory_used = memAmt;

    strcpy(r.big_o, "O(n)");

    if (wasFull == 1) {
        strcpy(r.status, "TABLE_FULL");
    }
    else {
        strcpy(r.status, "SUCCESS");
    }

    free(builtArr);
    return r;
}

AlgoResult hash_open_search(int* keys, int n, int table_size, int search_key) {
    if (n <= 0 || table_size <= 0) {
        AlgoResult r = create_result(1);
        strcpy(r.status, "INVALID_INPUT");
        return r;
    }
    if (n > table_size) {
        AlgoResult r = create_result(1);
        strcpy(r.status, "TABLE_OVERFLOW");
        return r;
    }

    // table dobara banao - search ke liye same structure chahiye
    long discardCnt = 0;
    int discardFull = 0;
    int *builtArr = makeOpenTable(keys, n, table_size, &discardCnt, &discardFull);

    if (builtArr == NULL) {
        AlgoResult r = create_result(1);
        strcpy(r.status, "OOM");
        return r;
    }

    int startSlot = search_key % table_size;
    if (startSlot < 0) {
        startSlot = startSlot + table_size;
    }

    clock_t clkA = clock();

    long probeNum = 0;
    int locatedAt = -1;

    int probeStep;
    for (probeStep = 0; probeStep < table_size; probeStep++) {
        probeNum = probeNum + 1;

        int checkSlot = (startSlot + probeStep) % table_size;

        if (builtArr[checkSlot] == -1) {
            break;  // empty slot - yahan tak search valid hai, aage nahi
        }
        if (builtArr[checkSlot] == search_key) {
            locatedAt = checkSlot;
            break;
        }
    }

    clock_t clkB = clock();

    AlgoResult r = create_result(1);
    r.steps = probeNum;
    r.time_ns = (double)(clkB - clkA) * 1e9 / (double)CLOCKS_PER_SEC;

    int memAmt = sizeof(AlgoResult);
    memAmt = memAmt + (table_size * sizeof(int));
    r.memory_used = memAmt;

    strcpy(r.big_o, "O(1)");
    r.outputSize = 1;
    r.output[0] = locatedAt;

    if (locatedAt >= 0) {
        strcpy(r.status, "FOUND");
    }
    else {
        strcpy(r.status, "NOT_FOUND");
    }

    free(builtArr);
    return r;
}
