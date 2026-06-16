#include "../scae.h"

AlgoResult job_sequencing(int* profit, int* deadline, int n) {
    if (n <= 0) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "INVALID_INPUT");
        return r;
    }

    // sabse bada deadline dhundho - slots ki count ke liye
    int latestDay = 0;
    int scanIdx;
    for (scanIdx = 0; scanIdx < n; scanIdx++) {
        if (deadline[scanIdx] > latestDay) {
            latestDay = deadline[scanIdx];
        }
    }

    int *daySlots = (int*) malloc(sizeof(int) * latestDay);
    if (daySlots == NULL) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "OOM");
        return r;
    }

    int clearIdx;
    for (clearIdx = 0; clearIdx < latestDay; clearIdx++) {
        daySlots[clearIdx] = -1;
    }

    int *jobOrder = (int*) malloc(sizeof(int) * n);
    if (jobOrder == NULL) {
        free(daySlots);
        AlgoResult r = create_result(0);
        strcpy(r.status, "OOM");
        return r;
    }

    int fillIdx;
    for (fillIdx = 0; fillIdx < n; fillIdx++) {
        jobOrder[fillIdx] = fillIdx;
    }

    // profit ke hisaab se descending order mein sort karo
    int outer;
    for (outer = 0; outer < n; outer++) {
        int bestPos = outer;

        int inner;
        for (inner = outer + 1; inner < n; inner++) {
            if (profit[jobOrder[inner]] > profit[jobOrder[bestPos]]) {
                bestPos = inner;
            }
        }

        if (bestPos != outer) {
            int swpTmp = jobOrder[outer];
            jobOrder[outer] = jobOrder[bestPos];
            jobOrder[bestPos] = swpTmp;
        }
    }

    AlgoResult r = create_result(n);
    r.steps = 0;
    strcpy(r.big_o, "O(n^2)");

    clock_t clkA = clock();

    // har job ko uske deadline se pehle ka slot do
    int sortPos;
    for (sortPos = 0; sortPos < n; sortPos++) {
        r.steps = r.steps + 1;

        int thisJob = jobOrder[sortPos];
        int dlLimit = deadline[thisJob];

        if (dlLimit > latestDay) {
            dlLimit = latestDay;
        }

        // sabse paas wala available slot dhundho
        int slotSearch = dlLimit - 1;
        while (slotSearch >= 0) {
            if (daySlots[slotSearch] == -1) {
                daySlots[slotSearch] = thisJob;
                break;
            }
            slotSearch = slotSearch - 1;
        }
    }

    clock_t clkB = clock();
    r.time_ns = (double)(clkB - clkA) * 1e9 / (double)CLOCKS_PER_SEC;

    int filledCount = 0;
    int dayIdx;
    for (dayIdx = 0; dayIdx < latestDay; dayIdx++) {
        if (daySlots[dayIdx] != -1) {
            r.output[filledCount] = daySlots[dayIdx];
            filledCount = filledCount + 1;
        }
    }

    r.outputSize = filledCount;

    int memAmt = sizeof(AlgoResult);
    memAmt = memAmt + ((n + latestDay) * sizeof(int));
    r.memory_used = memAmt;

    strcpy(r.status, "SUCCESS");

    free(daySlots);
    free(jobOrder);
    return r;
}
