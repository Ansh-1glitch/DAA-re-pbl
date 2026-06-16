#include "../scae.h"

// do sorted halves ko merge karta hai - temp buffer mein copy karke
static void mergeHalves(int* a, int* temperature, int lo, int mid, int hi, long* steps) {
    int leftpointer = lo;
    int rightpointer = mid + 1;
    int writedestination = lo;

    int copyloopinside;
    for (copyloopinside = lo; copyloopinside <= hi; copyloopinside++)
        temperature[copyloopinside] = a[copyloopinside];

    while (leftpointer <= mid && rightpointer <= hi) {
        (*steps) = (*steps) + 1;

        if (temperature[leftpointer] <= temperature[rightpointer]) {
            a[writedestination] = temperature[leftpointer];
            leftpointer++;
        } else {
            a[writedestination] = temperature[rightpointer];
            rightpointer++;
        }

        writedestination++;
    }

    // bache hue elements seedha copy karo
    while (leftpointer <= mid) {
        a[writedestination] = temperature[leftpointer];

        leftpointer++;
        writedestination++;
    }
    while (rightpointer <= hi) {
        a[writedestination] = temperature[rightpointer];
        rightpointer++;

        writedestination++;
    }
}


static void runMerge(int* a, int* temperature, int lo, int hi, long* steps) {
    int mid;
    if (lo >= hi)
        return;

    mid = lo + (hi - lo) / 2;
    runMerge(a, temperature, lo, mid, steps);

    runMerge(a, temperature, mid + 1, hi, steps);
    // ab dono halves sorted hain, merge karo
    mergeHalves(a, temperature, lo, mid, hi, steps);
}

AlgoResult merge_sort(int* arr, int n) {
    if (n <= 0) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "SUCCESS");
        return r;
    }

    AlgoResult r = create_result(n);

    int copyloop;
    for (copyloop = 0; copyloop < n; copyloop++)
        r.output[copyloop] = arr[copyloop];

    // merge ke liye temp buffer chahiye - ye extra space hai merge sort ka
    int* temperature = (int*)malloc(n * sizeof(int));

    if (temperature == NULL) {
        strcpy(r.status, "ERROR: malloc failed for temp buffer");
        return r;
    }

    // printf("DEBUG merge: temperature buffer ready, n=%d\n", n);

    clock_t clk1 = clock();
    runMerge(r.output, temperature, 0, n - 1, &r.steps);

    clock_t clk2 = clock();
    free(temperature);

    r.time_ns = (double)(clk2 - clk1) * 1e9 / (double)CLOCKS_PER_SEC;
    r.memory_used = sizeof(AlgoResult) + 2 * n * sizeof(int);

    r.outputSize = n;
    strcpy(r.big_o, "O(n log n)");
    strcpy(r.status, "SUCCESS");
    return r;
}
