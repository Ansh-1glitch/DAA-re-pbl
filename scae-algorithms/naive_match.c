#include "../scae.h"

AlgoResult naive_string_match(int* text, int text_len,
                               int* pattern, int pat_len) {
    int maxSlots, slidePos, chkPos, fullMatch;
    clock_t clkA, clkB;

    if (text_len <= 0 || pat_len <= 0 || pat_len > text_len) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "INVALID_INPUT");
        return r;
    }

    maxSlots = text_len - pat_len + 1;
    AlgoResult r = create_result(maxSlots);
    r.outputSize = 0;
    r.steps = 0;
    strcpy(r.big_o, "O(nm)");

    clkA = clock();

    // text pe sliding window - har position pe pattern check karo
    for (slidePos = 0; slidePos <= text_len - pat_len; slidePos++) {
        fullMatch = 1;
        for (chkPos = 0; chkPos < pat_len; chkPos++) {
            r.steps++;
            if (text[slidePos + chkPos] != pattern[chkPos]) {
                fullMatch = 0;
                break;
            }
        }
        if (fullMatch) {
            r.output[r.outputSize] = slidePos;
            r.outputSize++;
        }
    }

    clkB = clock();
    r.time_ns = (double)(clkB - clkA) * 1e9 / (double)CLOCKS_PER_SEC;
    r.memory_used = sizeof(AlgoResult) + maxSlots * sizeof(int);

    if (r.outputSize == 0) {
        strcpy(r.status, "NOT_FOUND");
    } else {
        strcpy(r.status, "FOUND");
    }

    return r;
}
