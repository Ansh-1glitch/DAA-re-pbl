#include "../scae.h"

static void xchg(int* a, int p, int q) {
    int t = a[p];
    a[p] = a[q];
    a[q] = t;
}

// lomuto partition scheme - pivot ko sahi jagah rakhta hai
static int lomuto(int* a, int lo, int hi, long* steps) {
    int pvt = a[hi];
    int wall = lo - 1;
    int s;

    for (s = lo; s <= hi - 1; s++) {
        (*steps)++;
        if (a[s] <= pvt) {
            wall++;
            xchg(a, wall, s);
        }
    }

    xchg(a, wall + 1, hi);
    return wall + 1;
}

static void qs(int* a, int lo, int hi, long* steps) {
    int rp, p;
    if (lo >= hi)
        return;

    // random pivot lao - worst case se bachao
    rp = lo + rand() % (hi - lo + 1);
    xchg(a, rp, hi);

    p = lomuto(a, lo, hi, steps);
    qs(a, lo, p - 1, steps);
    qs(a, p + 1, hi, steps);
}

AlgoResult quick_sort(int* arr, int n) {
    if (n <= 0) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "SUCCESS");
        return r;
    }

    AlgoResult r = create_result(n);

    int ci;
    for (ci = 0; ci < n; ci++)
        r.output[ci] = arr[ci];

    srand(42);  // seed fix rakho - consistent results ke liye

    clock_t start = clock();
    qs(r.output, 0, n - 1, &r.steps);
    clock_t finish = clock();

    r.time_ns = (double)(finish - start) * 1e9 / (double)CLOCKS_PER_SEC;
    r.memory_used = sizeof(AlgoResult) + n * sizeof(int);
    r.outputSize = n;
    strcpy(r.big_o, "O(n log n)");
    strcpy(r.status, "SUCCESS");
    return r;
}
