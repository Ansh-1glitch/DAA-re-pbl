#include "../scae.h"

#define RK_BASE 31LL
#define RK_MOD  1000000007LL

AlgoResult rabin_karp_search(int* text, int text_len,
                              int* pattern, int pat_len) {
    int maxSlots, ws, verifyPos, hashMatch;
    int hx;
    long long hpow, phash, whash;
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
    strcpy(r.big_o, "O(n+m)");

    // BASE^(m-1) pehle compute karo - rolling hash ke liye chahiye ye
    hpow = 1;
    for (hx = 0; hx < pat_len - 1; hx++)
        hpow = (hpow * RK_BASE) % RK_MOD;

    phash = 0;
    whash = 0;
    for (hx = 0; hx < pat_len; hx++) {
        phash = (phash * RK_BASE + (long long)pattern[hx]) % RK_MOD;
        whash = (whash * RK_BASE + (long long)text[hx]) % RK_MOD;
    }

    clkA = clock();

    for (ws = 0; ws <= text_len - pat_len; ws++) {
        if (whash == phash) {
            // hash match mila - ab actually verify karo (collision possible hai)
            hashMatch = 1;
            for (verifyPos = 0; verifyPos < pat_len; verifyPos++) {
                r.steps++;
                if (text[ws + verifyPos] != pattern[verifyPos]) {
                    hashMatch = 0;
                    break;
                }
            }
            if (hashMatch) {
                r.output[r.outputSize] = ws;
                r.outputSize++;
            }
        }

        if (ws < text_len - pat_len) {
            whash = (whash - (long long)text[ws] * hpow % RK_MOD + RK_MOD) % RK_MOD;
            whash = (whash * RK_BASE + (long long)text[ws + pat_len]) % RK_MOD;
        }
    }

    clkB = clock();
    r.time_ns = (double)(clkB - clkA) * 1e9 / (double)CLOCKS_PER_SEC;
    r.memory_used = sizeof(AlgoResult) + maxSlots * sizeof(int);

    if (r.outputSize > 0) {
        strcpy(r.status, "FOUND");
    } else {
        strcpy(r.status, "NOT_FOUND");
    }

    return r;
}
