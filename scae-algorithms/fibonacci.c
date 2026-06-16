#include "../scae.h"

// naive fibonacci - exponential time, college mein sikhate hain isko
static long plainFib(int num, long* counter) {
    *counter = *counter + 1;

    if (num <= 0) {
        return 0;
    }
    if (num == 1) {
        return 1;
    }

    long leftPart = plainFib(num - 1, counter);

    long rightPart = plainFib(num - 2, counter);
    return leftPart + rightPart;
}


AlgoResult fibonacci_naive(int n) {
    if (n > 40) {
        // 40 se bada? nahi kar sakte - too slow yaar exponential hai
        AlgoResult resultalgo = create_result(0);
        strcpy(resultalgo.status, "TOO_LARGE");
        strcpy(resultalgo.big_o, "O(2^n)");
        return resultalgo;
    }

    AlgoResult resultalgo = create_result(1);

    strcpy(resultalgo.big_o, "O(2^n)");
    resultalgo.outputSize = 1;

    clock_t clkS = clock();
    long ans = plainFib(n, &resultalgo.steps);
    clock_t clkE = clock();

    // printf("DEBUG fib_naive: fib(%d) = %ld, steps=%ld\n", n, ans, resultalgo.steps);

    resultalgo.time_ns = (double)(clkE - clkS) * 1e9 / (double)CLOCKS_PER_SEC;

    resultalgo.output[0] = (int) ans;
    int memAmt = sizeof(AlgoResult);
    memAmt = memAmt + sizeof(int);
    resultalgo.memory_used = memAmt;

    strcpy(resultalgo.status, "SUCCESS");
    return resultalgo;
}



// memoized version - pehle dekho cache mein, nahi mila toh compute karo
static long cachedFib(int num, int* cache, long* counter) {
    if (num <= 0) {
        return 0;
    }
    if (num == 1) {
        return 1;
    }

    if (cache[num] != -1) {
        return (long) cache[num];  // cache hit - kaam halka ho gaya
    }

    *counter = *counter + 1;

    long part1 = cachedFib(num - 1, cache, counter);
    long part2 = cachedFib(num - 2, cache, counter);

    cache[num] = (int) (part1 + part2);
    return (long) cache[num];
}

AlgoResult fibonacci_memo(int n) {

    if (n > 80) {
        AlgoResult resultalgo = create_result(0);
        strcpy(resultalgo.status, "TOO_LARGE");
        strcpy(resultalgo.big_o, "O(n)");
        return resultalgo;
    }

    AlgoResult resultalgo = create_result(1);
    strcpy(resultalgo.big_o, "O(n)");
    resultalgo.outputSize = 1;

    if (n <= 0) {

        resultalgo.output[0] = 0;
        strcpy(resultalgo.status, "SUCCESS");
        int smallmem = sizeof(AlgoResult) + sizeof(int);
        resultalgo.memory_used = smallmem;
        return resultalgo;
    }

    if (n == 1) {
        resultalgo.output[0] = 1;
        strcpy(resultalgo.status, "SUCCESS");

        int smallmem = sizeof(AlgoResult) + sizeof(int);
        resultalgo.memory_used = smallmem;
        return resultalgo;
    }

    int *cache = (int*) malloc(sizeof(int) * (n + 1));
    if (cache == NULL) {
        strcpy(resultalgo.status, "NOT_FOUND");
        return resultalgo;
    }

    // printf("DEBUG memo: cache alloc ok for n=%d\n", n);

    int indexfill;
    for (indexfill = 0; indexfill <= n; indexfill++) {
        cache[indexfill] = -1;
    }

    clock_t clkS = clock();

    long ans = cachedFib(n, cache, &resultalgo.steps);
    clock_t clkE = clock();

    resultalgo.time_ns = (double)(clkE - clkS) * 1e9 / (double)CLOCKS_PER_SEC;
    resultalgo.output[0] = (int) ans;

    int memAmt = sizeof(AlgoResult);
    memAmt = memAmt + sizeof(int);

    memAmt = memAmt + ((n + 1) * sizeof(int));
    resultalgo.memory_used = memAmt;

    free(cache);
    strcpy(resultalgo.status, "SUCCESS");
    return resultalgo;
}
