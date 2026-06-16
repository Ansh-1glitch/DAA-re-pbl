#include "../scae.h"

AlgoResult selection_sort(int* arr, int n) {
    if (n <= 0) {
        AlgoResult r = create_result(0);
        strcpy(r.status, "SUCCESS");
        return r;
    }

    AlgoResult r = create_result(n);

    // pehle copy karo - original array ko mat chhuo yaar
    int copyloop;
    for (copyloop = 0; copyloop < n; copyloop++)
        r.output[copyloop] = arr[copyloop];

    // printf("DEBUG sel: array copied ok, n=%d\n", n);

    clock_t clkA = clock();

    int pas = 0;

    while (pas < n - 1) {
        // is pass mein remaining part mein sabse chhota dhundho
        int chota = pas;

        int scaning;
        for (scaning = pas + 1; scaning < n; scaning++) {
            r.steps = r.steps + 1;

            if (r.output[scaning] < r.output[chota])
                chota = scaning;
        }

        // swap sirf tab karo jab zaroorat ho - selection sort ki khasiyat
        if (chota != pas) {

            int rokna = r.output[pas];
            r.output[pas] = r.output[chota];
            r.output[chota] = rokna;
        }

        pas++;
    }

    clock_t clkB = clock();

    r.time_ns = (double)(clkB - clkA) * 1e9 / (double)CLOCKS_PER_SEC;
    r.outputSize = n;

    r.memory_used = sizeof(AlgoResult) + n * sizeof(int);
    strcpy(r.big_o, "O(n^2)");
    strcpy(r.status, "SUCCESS");
    return r;
}
