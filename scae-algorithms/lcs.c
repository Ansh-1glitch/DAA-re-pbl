#include "../scae.h"

AlgoResult lcs(int* seq1, int len1, int* seq2, int len2) {
    int row, col, upV, leftV, slen, ptr, fillSeq;
    int* table;
    int* subseq;
    long opCnt;
    clock_t timeA, timeB;

    if (len1 <= 0 || len2 <= 0) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "INVALID_INPUT");
        return r;
    }

    if ((long long)len1 * len2 > 5000000L) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "TOO_LARGE");
        strcpy(r.big_o, "O(mn)");
        return r;
    }

    table = (int*)calloc((long)(len1 + 1) * (len2 + 1), sizeof(int));
    if (table == NULL) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "OOM");
        return r;
    }

    timeA = clock();
    opCnt = 0;

    // DP table fill karo - ek ek cell compute karo
    for (row = 1; row <= len1; row++) {
        for (col = 1; col <= len2; col++) {
            opCnt++;
            if (seq1[row - 1] == seq2[col - 1]) {
                table[(long)row * (len2 + 1) + col] =
                    table[(long)(row - 1) * (len2 + 1) + (col - 1)] + 1;
            } else {
                upV   = table[(long)(row - 1) * (len2 + 1) + col];
                leftV = table[(long)row * (len2 + 1) + (col - 1)];
                table[(long)row * (len2 + 1) + col] = (upV > leftV) ? upV : leftV;
            }
        }
    }

    timeB = clock();
    slen  = table[(long)len1 * (len2 + 1) + len2];

    subseq = (int*)malloc((slen + 1) * sizeof(int));

    // backtrack karo - actual subsequence reconstruct karo
    row = len1;
    col = len2;
    ptr = slen - 1;
    while (row > 0 && col > 0) {
        if (seq1[row - 1] == seq2[col - 1]) {
            subseq[ptr] = seq1[row - 1];
            ptr--;
            row--;
            col--;
        } else if (table[(long)(row - 1) * (len2 + 1) + col] >
                   table[(long)row * (len2 + 1) + (col - 1)]) {
            row--;
        } else {
            col--;
        }
    }

    AlgoResult res = create_result(slen + 1);
    res.output[0] = slen;
    for (fillSeq = 0; fillSeq < slen; fillSeq++)
        res.output[fillSeq + 1] = subseq[fillSeq];

    res.outputSize  = slen + 1;
    res.steps       = opCnt;
    res.time_ns     = (double)(timeB - timeA) * 1e9 / (double)CLOCKS_PER_SEC;
    res.memory_used = sizeof(AlgoResult) + (long)(len1 + 1) * (len2 + 1) * sizeof(int);
    strcpy(res.big_o, "O(mn)");
    strcpy(res.status, "SUCCESS");

    free(table);
    free(subseq);
    return res;
}
