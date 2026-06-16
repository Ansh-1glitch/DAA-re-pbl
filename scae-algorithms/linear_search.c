#include "../scae.h"

AlgoResult linear_search(int* arr, int n, int key) {

    // seedha scan - ek ek check karo, koi shortcut nahi hai
    AlgoResult algores = create_result(1);
    strcpy(algores.big_o, "O(n)");

    algores.outputSize = 1;
    clock_t tickA = clock();

    int hitfound = 0;

    int posscan;
    for (posscan = 0; posscan < n; posscan++) {
        algores.steps++;
        if (arr[posscan] == key) {
            algores.output[0] = posscan;

            strcpy(algores.status, "FOUND");
            hitfound = 1;
            break;
        }
    }

    // printf("DEBUG linear: posscan ended at %d, hitfound=%d\n", posscan, hitfound);

    clock_t tickB = clock();

    if (hitfound == 0) {
        algores.output[0] = -1;
        strcpy(algores.status, "NOT_FOUND");  // nahi mila bhai - poora check kiya
    }

    algores.time_ns = (double)(tickB - tickA) * 1e9 / (double)CLOCKS_PER_SEC;

    algores.memory_used = sizeof(AlgoResult) + sizeof(int);
    return algores;
}



AlgoResult linear_search_sentinel(int* arr, int n, int key) {

    // sentinel trick: target ko end mein daalo toh boundary check nahi chahiye
    // ek comparison bachti hai - smart optimization hai ye
    int backsavedis;
    clock_t tickA, tickB;

    AlgoResult algores = create_result(1);
    strcpy(algores.big_o, "O(n)");
    algores.outputSize = 1;

    tickA = clock();
    // last element bachao, uski jagah pe key daalo
    backsavedis = arr[n - 1];

    arr[n - 1] = key;
    // printf("DEBUG sentinel: backsavedis=%d, key=%d\n", backsavedis, key);

    int poscur = 0;
    while (arr[poscur] != key) {

        algores.steps++;
        poscur++;
    }
    algores.steps++;  // last comparison bhi count karo

    arr[n - 1] = backsavedis;  // restore karo warna original array kharab ho jaata

    if (poscur < n - 1 || backsavedis == key) {
        algores.output[0] = poscur;
        strcpy(algores.status, "FOUND");
    } else {

        algores.output[0] = -1;
        strcpy(algores.status, "NOT_FOUND");
    }

    tickB = clock();
    algores.time_ns = (double)(tickB - tickA) * 1e9 / (double)CLOCKS_PER_SEC;
    algores.memory_used = sizeof(AlgoResult) + sizeof(int) * 2;

    return algores;
}
