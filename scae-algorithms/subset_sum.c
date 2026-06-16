#include "../scae.h"

static int g_picks[25];
static int g_pickCnt = 0;

static int bt_solve(int* arr, int n, int target, int pos, int runSum, long* steps) {
    int prevCnt;

    (*steps)++;

    if (runSum == target)
        return 1;
    if (runSum > target || pos >= n)
        return 0;

    // include karo current element
    prevCnt = g_pickCnt;
    g_picks[g_pickCnt] = pos;
    g_pickCnt++;
    if (bt_solve(arr, n, target, pos + 1, runSum + arr[pos], steps) == 1)
        return 1;
    g_pickCnt = prevCnt;

    // skip karo current element
    if (bt_solve(arr, n, target, pos + 1, runSum, steps) == 1)
        return 1;

    return 0;
}

AlgoResult subset_sum(int* arr, int n, int target) {
    int itemIdx, weightCap;
    long dpSz;
    int possible;
    int* picked;
    int numPicked;
    char big_o[20];
    long stepCount;
    int colCount;
    int* dp;
    int rem, hold;
    clock_t clkS, clkE;

    if (n <= 0) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "INVALID_INPUT");
        return r;
    }
    if (target < 0) {
        AlgoResult r = create_result(1);
        r.output[0] = 0;
        r.outputSize = 1;
        strcpy(r.status, "NO_SUBSET");
        return r;
    }
    if (target == 0) {
        // empty subset hi answer hai
        AlgoResult r = create_result(1);
        r.output[0] = 1;
        r.outputSize = 1;
        strcpy(r.big_o, "O(nW)");
        strcpy(r.status, "SUBSET_FOUND");
        return r;
    }

    clkS      = clock();
    stepCount = 0;
    picked    = NULL;
    numPicked = 0;
    possible  = 0;

    dpSz = (long)n * target;

    if (dpSz <= 1000000L) {
        strcpy(big_o, "O(nW)");

        colCount = target + 1;
        dp = (int*)calloc((long)(n + 1) * colCount, sizeof(int));
        if (dp == NULL) {
            AlgoResult r = create_result(0);
            strcpy(r.status, "OOM");
            return r;
        }

        dp[0] = 1;  // empty subset se sum 0 banta hai - base case

        for (itemIdx = 1; itemIdx <= n; itemIdx++) {
            for (weightCap = target; weightCap >= 0; weightCap--) {
                stepCount++;
                dp[(long)itemIdx * colCount + weightCap] = dp[(long)(itemIdx - 1) * colCount + weightCap];
                if (weightCap >= arr[itemIdx - 1] && dp[(long)(itemIdx - 1) * colCount + weightCap - arr[itemIdx - 1]] == 1)
                    dp[(long)itemIdx * colCount + weightCap] = 1;
            }
        }

        possible = dp[(long)n * colCount + target];

        if (possible == 1) {
            picked = (int*)malloc(n * sizeof(int));
            rem = target;
            for (itemIdx = n; itemIdx >= 1 && rem > 0; itemIdx--) {
                if (dp[(long)(itemIdx - 1) * colCount + rem] == 0) {
                    picked[numPicked] = itemIdx - 1;
                    numPicked++;
                    rem = rem - arr[itemIdx - 1];
                }
            }
            // reverse karo - index order mein chahiye
            int left = 0, right = numPicked - 1;
            while (left < right) {
                hold           = picked[left];
                picked[left]   = picked[right];
                picked[right]  = hold;
                left++;
                right--;
            }
        }
        free(dp);

    } else if (n <= 20) {
        strcpy(big_o, "O(2^n)");

        g_pickCnt = 0;
        possible  = bt_solve(arr, n, target, 0, 0, &stepCount);

        if (possible == 1) {
            numPicked = g_pickCnt;
            picked    = (int*)malloc(numPicked * sizeof(int));
            for (itemIdx = 0; itemIdx < numPicked; itemIdx++)
                picked[itemIdx] = g_picks[itemIdx];
        }

    } else {
        AlgoResult r = create_result(0);
        strcpy(r.status, "TOO_LARGE");
        strcpy(r.big_o, "O(nW)");
        return r;
    }

    clkE = clock();

    AlgoResult r = create_result(1 + (possible == 1 ? numPicked : 0));
    r.output[0] = (possible == 1 ? 1 : 0);
    for (itemIdx = 0; itemIdx < numPicked; itemIdx++)
        r.output[1 + itemIdx] = picked[itemIdx];

    r.outputSize  = 1 + (possible == 1 ? numPicked : 0);
    r.steps       = stepCount;
    r.time_ns     = (double)(clkE - clkS) * 1e9 / (double)CLOCKS_PER_SEC;
    r.memory_used = sizeof(AlgoResult) + (long)n * target * sizeof(int);
    strcpy(r.big_o, big_o);

    if (possible == 1)
        strcpy(r.status, "SUBSET_FOUND");
    else
        strcpy(r.status, "NO_SUBSET");

    if (picked != NULL)
        free(picked);
    return r;
}
