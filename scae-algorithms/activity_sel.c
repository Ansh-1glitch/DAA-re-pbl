#include "../scae.h"

AlgoResult activity_selection(int* start, int* finish, int n) {
    if (n <= 0) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "INVALID_INPUT");
        return r;
    }

    AlgoResult r = create_result(n);
    r.outputSize = 0;
    r.steps = 0;
    strcpy(r.big_o, "O(n^2)");

    int *jobOrder = (int*) malloc(sizeof(int) * n);
    if (jobOrder == NULL) {
        strcpy(r.status, "OOM");
        return r;
    }

    int initIdx;
    for (initIdx = 0; initIdx < n; initIdx++) {
        jobOrder[initIdx] = initIdx;
    }

    // sabse pehle finish time ke order mein sort karo
    int sortPass, scanJob, minPos, swapHold;
    for (sortPass = 0; sortPass < n; sortPass++) {
        minPos = sortPass;
        for (scanJob = sortPass + 1; scanJob < n; scanJob++) {
            if (finish[jobOrder[scanJob]] < finish[jobOrder[minPos]]) {
                minPos = scanJob;
            }
        }
        if (minPos != sortPass) {
            swapHold = jobOrder[sortPass];
            jobOrder[sortPass] = jobOrder[minPos];
            jobOrder[minPos] = swapHold;
        }
    }

    clock_t clkA = clock();

    // greedy: jo pehle khatam ho usse pick karo
    int lastEndTime = -1;
    int jobIdx;
    for (jobIdx = 0; jobIdx < n; jobIdx++) {
        r.steps = r.steps + 1;

        int thisJob = jobOrder[jobIdx];

        if (start[thisJob] >= lastEndTime) {
            r.output[r.outputSize] = thisJob;
            r.outputSize = r.outputSize + 1;
            lastEndTime = finish[thisJob];
        }
    }

    clock_t clkB = clock();

    double timeDiff = (double)(clkB - clkA);
    r.time_ns = timeDiff * 1000000000.0 / CLOCKS_PER_SEC;

    int memAmt = sizeof(AlgoResult);
    memAmt = memAmt + (n * sizeof(int) * 2);
    r.memory_used = memAmt;

    strcpy(r.status, "SUCCESS");

    free(jobOrder);
    return r;
}
