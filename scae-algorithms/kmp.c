#include "../scae.h"

// failure function banao - mismatch pe kitna peeche jaana hai
static void makeFailTable(int* pattern, int patLen, int* failArr) {
    failArr[0] = 0;
    int prefMatch = 0;

    int patIdx;
    for (patIdx = 1; patIdx < patLen; patIdx++) {
        while (prefMatch > 0 && pattern[prefMatch] != pattern[patIdx]) {
            prefMatch = failArr[prefMatch - 1];
        }

        if (pattern[prefMatch] == pattern[patIdx]) {
            prefMatch = prefMatch + 1;
        }

        failArr[patIdx] = prefMatch;
    }
}

AlgoResult kmp_search(int* text, int text_len, int* pattern, int pat_len) {
    if (text_len <= 0 || pat_len <= 0 || pat_len > text_len) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "INVALID_INPUT");
        return r;
    }

    int maxMatches = text_len - pat_len + 1;
    AlgoResult r = create_result(maxMatches);
    r.outputSize = 0;
    r.steps = 0;
    strcpy(r.big_o, "O(n+m)");

    int *failArr = (int*) calloc(pat_len, sizeof(int));
    if (failArr == NULL) {
        strcpy(r.status, "OOM");
        return r;
    }

    makeFailTable(pattern, pat_len, failArr);

    clock_t clkA = clock();

    // KMP magic - kabhi bhi poora restart nahi karta
    int matchLen = 0;
    int textPos;
    for (textPos = 0; textPos < text_len; textPos++) {
        r.steps = r.steps + 1;

        while (matchLen > 0 && pattern[matchLen] != text[textPos]) {
            matchLen = failArr[matchLen - 1];
        }

        if (pattern[matchLen] == text[textPos]) {
            matchLen = matchLen + 1;
        }

        if (matchLen == pat_len) {
            int hitPos = textPos - pat_len + 1;
            r.output[r.outputSize] = hitPos;
            r.outputSize = r.outputSize + 1;

            matchLen = failArr[matchLen - 1];
        }
    }

    clock_t clkB = clock();
    r.time_ns = (double)(clkB - clkA) * 1e9 / (double)CLOCKS_PER_SEC;

    int memAmt = sizeof(AlgoResult);
    memAmt = memAmt + ((maxMatches + pat_len) * sizeof(int));
    r.memory_used = memAmt;

    if (r.outputSize > 0) {
        strcpy(r.status, "FOUND");
    }
    else {
        strcpy(r.status, "NOT_FOUND");
    }

    free(failArr);
    return r;
}
