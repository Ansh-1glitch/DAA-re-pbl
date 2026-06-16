// ==============================================================
//   test_unit2.c — SCAE Unit Tests: Sorting Algorithms
//   Tests for: bubble, insertion, selection, counting,
//              merge, quick, heap sort
//
//   CRITICAL property tested everywhere:
//   Original array must be UNCHANGED after sort —
//   sorts work on a COPY. Streamlit ka data safe rehna chahiye!
//
//   Compile (Makefile test target use karo):
//     mingw32-make test
//   OR compile directly:
//     gcc -O2 -Wall -I.. tests/test_unit2.c -L. -lscae -lm -o test_runner2.exe
// ==============================================================

#include "../scae.h"
#include <assert.h>


// ==============================================================
//   HELPERS
// ==============================================================

#define PASS(name) printf("[PASS] %s\n", name)

// Sorted check — returns 1 if arr is non-decreasing, 0 otherwise
static int is_sorted(int* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        if (arr[i] > arr[i + 1]) return 0;
    }
    return 1;
}

// Array equality check — returns 1 if equal, 0 otherwise
static int arrays_equal(int* a, int* b, int n) {
    for (int i = 0; i < n; i++) {
        if (a[i] != b[i]) return 0;
    }
    return 1;
}

// ==============================================================
//   GENERIC SORT TEST MACRO
//   Ek macro se sab sorts ka same test pattern chalao —
//   DRY principle! (Don't Repeat Yourself — Hinglish: ek baar likho!)
//
//   Usage: RUN_SORT_TEST(bubble_sort, arr, n, label)
//   Checks: output sorted, original unchanged, free_result called
// ==============================================================
#define RUN_SORT_TEST(sort_fn, arr, n, label)                         \
    do {                                                               \
        int _first = (n) > 0 ? (arr)[0] : 0;                         \
        AlgoResult _r = sort_fn(arr, n);                              \
        assert(strcmp(_r.status, "SUCCESS") == 0);                    \
        assert(is_sorted(_r.output, _r.outputSize));                  \
        if ((n) > 0) assert((arr)[0] == _first); /* orig unchanged */ \
        free_result(&_r);                                             \
        PASS(label);                                                   \
    } while(0)


// ==============================================================
//   TESTS: bubble_sort
// ==============================================================

void test_bubble_already_sorted(void) {
    int arr[] = {1, 2, 3, 4, 5};
    int first = arr[0];
    AlgoResult r = bubble_sort(arr, 5);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(is_sorted(r.output, r.outputSize));
    assert(arr[0] == first);  // Original array unchanged!
    free_result(&r);
    PASS("bubble: already sorted {1,2,3,4,5}");
}

void test_bubble_reverse(void) {
    int arr[] = {5, 4, 3, 2, 1};
    int expected[] = {1, 2, 3, 4, 5};
    int first = arr[0];
    AlgoResult r = bubble_sort(arr, 5);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(arrays_equal(r.output, expected, 5));
    assert(arr[0] == first);  // arr[0] still 5, not 1!
    free_result(&r);
    PASS("bubble: reverse {5,4,3,2,1} -> {1,2,3,4,5}");
}

void test_bubble_random(void) {
    int arr[] = {3, 1, 4, 1, 5, 9, 2, 6};
    int expected[] = {1, 1, 2, 3, 4, 5, 6, 9};
    int first = arr[0];
    AlgoResult r = bubble_sort(arr, 8);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(arrays_equal(r.output, expected, 8));
    assert(arr[0] == first);
    free_result(&r);
    PASS("bubble: random {3,1,4,1,5,9,2,6} -> {1,1,2,3,4,5,6,9}");
}

void test_bubble_single(void) {
    int arr[] = {42};
    AlgoResult r = bubble_sort(arr, 1);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(r.output[0] == 42);
    assert(arr[0] == 42);
    free_result(&r);
    PASS("bubble: single element {42}");
}

void test_bubble_all_same(void) {
    int arr[] = {7, 7, 7, 7};
    int expected[] = {7, 7, 7, 7};
    AlgoResult r = bubble_sort(arr, 4);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(arrays_equal(r.output, expected, 4));
    assert(arr[0] == 7);
    free_result(&r);
    PASS("bubble: all same {7,7,7,7}");
}


// ==============================================================
//   TESTS: insertion_sort
// ==============================================================

void test_insertion_already_sorted(void) {
    int arr[] = {1, 2, 3, 4, 5};
    int first = arr[0];
    AlgoResult r = insertion_sort(arr, 5);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(is_sorted(r.output, r.outputSize));
    assert(arr[0] == first);
    free_result(&r);
    PASS("insertion: already sorted {1,2,3,4,5}");
}

void test_insertion_reverse(void) {
    int arr[] = {5, 4, 3, 2, 1};
    int expected[] = {1, 2, 3, 4, 5};
    int first = arr[0];
    AlgoResult r = insertion_sort(arr, 5);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(arrays_equal(r.output, expected, 5));
    assert(arr[0] == first);
    free_result(&r);
    PASS("insertion: reverse {5,4,3,2,1} -> {1,2,3,4,5}");
}

void test_insertion_random(void) {
    int arr[] = {3, 1, 4, 1, 5, 9, 2, 6};
    int expected[] = {1, 1, 2, 3, 4, 5, 6, 9};
    int first = arr[0];
    AlgoResult r = insertion_sort(arr, 8);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(arrays_equal(r.output, expected, 8));
    assert(arr[0] == first);
    free_result(&r);
    PASS("insertion: random {3,1,4,1,5,9,2,6} -> {1,1,2,3,4,5,6,9}");
}

void test_insertion_single(void) {
    int arr[] = {42};
    AlgoResult r = insertion_sort(arr, 1);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(r.output[0] == 42);
    assert(arr[0] == 42);
    free_result(&r);
    PASS("insertion: single element {42}");
}

void test_insertion_all_same(void) {
    int arr[] = {7, 7, 7, 7};
    int expected[] = {7, 7, 7, 7};
    AlgoResult r = insertion_sort(arr, 4);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(arrays_equal(r.output, expected, 4));
    assert(arr[0] == 7);
    free_result(&r);
    PASS("insertion: all same {7,7,7,7}");
}


// ==============================================================
//   TESTS: selection_sort
// ==============================================================

void test_selection_already_sorted(void) {
    int arr[] = {1, 2, 3, 4, 5};
    int first = arr[0];
    AlgoResult r = selection_sort(arr, 5);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(is_sorted(r.output, r.outputSize));
    assert(arr[0] == first);
    free_result(&r);
    PASS("selection: already sorted {1,2,3,4,5}");
}

void test_selection_reverse(void) {
    int arr[] = {5, 4, 3, 2, 1};
    int expected[] = {1, 2, 3, 4, 5};
    int first = arr[0];
    AlgoResult r = selection_sort(arr, 5);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(arrays_equal(r.output, expected, 5));
    assert(arr[0] == first);
    free_result(&r);
    PASS("selection: reverse {5,4,3,2,1} -> {1,2,3,4,5}");
}

void test_selection_random(void) {
    int arr[] = {3, 1, 4, 1, 5, 9, 2, 6};
    int expected[] = {1, 1, 2, 3, 4, 5, 6, 9};
    int first = arr[0];
    AlgoResult r = selection_sort(arr, 8);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(arrays_equal(r.output, expected, 8));
    assert(arr[0] == first);
    free_result(&r);
    PASS("selection: random {3,1,4,1,5,9,2,6} -> {1,1,2,3,4,5,6,9}");
}

void test_selection_single(void) {
    int arr[] = {42};
    AlgoResult r = selection_sort(arr, 1);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(r.output[0] == 42);
    assert(arr[0] == 42);
    free_result(&r);
    PASS("selection: single element {42}");
}

void test_selection_all_same(void) {
    int arr[] = {7, 7, 7, 7};
    int expected[] = {7, 7, 7, 7};
    AlgoResult r = selection_sort(arr, 4);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(arrays_equal(r.output, expected, 4));
    assert(arr[0] == 7);
    free_result(&r);
    PASS("selection: all same {7,7,7,7}");
}


// ==============================================================
//   TESTS: counting_sort
//   Extra tests: n=0 empty case and max > 100000 TOO_LARGE
// ==============================================================

void test_counting_already_sorted(void) {
    int arr[] = {1, 2, 3, 4, 5};
    int first = arr[0];
    AlgoResult r = counting_sort(arr, 5);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(is_sorted(r.output, r.outputSize));
    assert(arr[0] == first);
    free_result(&r);
    PASS("counting: already sorted {1,2,3,4,5}");
}

void test_counting_reverse(void) {
    int arr[] = {5, 4, 3, 2, 1};
    int expected[] = {1, 2, 3, 4, 5};
    int first = arr[0];
    AlgoResult r = counting_sort(arr, 5);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(arrays_equal(r.output, expected, 5));
    assert(arr[0] == first);
    free_result(&r);
    PASS("counting: reverse {5,4,3,2,1} -> {1,2,3,4,5}");
}

void test_counting_random(void) {
    int arr[] = {3, 1, 4, 1, 5, 9, 2, 6};
    int expected[] = {1, 1, 2, 3, 4, 5, 6, 9};
    int first = arr[0];
    AlgoResult r = counting_sort(arr, 8);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(arrays_equal(r.output, expected, 8));
    assert(arr[0] == first);
    free_result(&r);
    PASS("counting: random {3,1,4,1,5,9,2,6} -> {1,1,2,3,4,5,6,9}");
}

void test_counting_single(void) {
    int arr[] = {42};
    AlgoResult r = counting_sort(arr, 1);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(r.output[0] == 42);
    assert(arr[0] == 42);
    free_result(&r);
    PASS("counting: single element {42}");
}

void test_counting_all_same(void) {
    int arr[] = {7, 7, 7, 7};
    int expected[] = {7, 7, 7, 7};
    AlgoResult r = counting_sort(arr, 4);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(arrays_equal(r.output, expected, 4));
    assert(arr[0] == 7);
    free_result(&r);
    PASS("counting: all same {7,7,7,7}");
}

// Extra test 6: n=0
void test_counting_empty(void) {
    // n=0 — empty array, koi kaam nahi
    AlgoResult r = counting_sort(NULL, 0);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(r.outputSize == 0);
    free_result(&r);
    PASS("counting: n=0 empty -> outputSize=0, SUCCESS");
}

// Extra test 7: max > 100000 — TOO_LARGE guard
void test_counting_too_large(void) {
    // max value = 200000 > 100000 limit
    // count array would need 200001 ints = ~800KB — nahi karna!
    int arr[] = {1, 200000, 3};
    AlgoResult r = counting_sort(arr, 3);
    assert(strcmp(r.status, "TOO_LARGE") == 0);
    assert(arr[0] == 1);  // Original unchanged even on TOO_LARGE
    free_result(&r);
    PASS("counting: max>100000 -> status=TOO_LARGE");
}


// ==============================================================
//   TESTS: merge_sort
// ==============================================================

void test_merge_already_sorted(void) {
    int arr[] = {1, 2, 3, 4, 5};
    int first = arr[0];
    AlgoResult r = merge_sort(arr, 5);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(is_sorted(r.output, r.outputSize));
    assert(arr[0] == first);
    free_result(&r);
    PASS("merge: already sorted {1,2,3,4,5}");
}

void test_merge_reverse(void) {
    int arr[] = {5, 4, 3, 2, 1};
    int expected[] = {1, 2, 3, 4, 5};
    int first = arr[0];
    AlgoResult r = merge_sort(arr, 5);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(arrays_equal(r.output, expected, 5));
    assert(arr[0] == first);
    free_result(&r);
    PASS("merge: reverse {5,4,3,2,1} -> {1,2,3,4,5}");
}

void test_merge_random(void) {
    int arr[] = {3, 1, 4, 1, 5, 9, 2, 6};
    int expected[] = {1, 1, 2, 3, 4, 5, 6, 9};
    int first = arr[0];
    AlgoResult r = merge_sort(arr, 8);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(arrays_equal(r.output, expected, 8));
    assert(arr[0] == first);
    free_result(&r);
    PASS("merge: random {3,1,4,1,5,9,2,6} -> {1,1,2,3,4,5,6,9}");
}

void test_merge_single(void) {
    int arr[] = {42};
    AlgoResult r = merge_sort(arr, 1);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(r.output[0] == 42);
    assert(arr[0] == 42);
    free_result(&r);
    PASS("merge: single element {42}");
}

void test_merge_all_same(void) {
    int arr[] = {7, 7, 7, 7};
    int expected[] = {7, 7, 7, 7};
    AlgoResult r = merge_sort(arr, 4);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(arrays_equal(r.output, expected, 4));
    assert(arr[0] == 7);
    free_result(&r);
    PASS("merge: all same {7,7,7,7}");
}


// ==============================================================
//   TESTS: quick_sort
// ==============================================================

void test_quick_already_sorted(void) {
    int arr[] = {1, 2, 3, 4, 5};
    int first = arr[0];
    AlgoResult r = quick_sort(arr, 5);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(is_sorted(r.output, r.outputSize));
    assert(arr[0] == first);
    free_result(&r);
    PASS("quick: already sorted {1,2,3,4,5}");
}

void test_quick_reverse(void) {
    int arr[] = {5, 4, 3, 2, 1};
    int expected[] = {1, 2, 3, 4, 5};
    int first = arr[0];
    AlgoResult r = quick_sort(arr, 5);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(arrays_equal(r.output, expected, 5));
    assert(arr[0] == first);
    free_result(&r);
    PASS("quick: reverse {5,4,3,2,1} -> {1,2,3,4,5}");
}

void test_quick_random(void) {
    int arr[] = {3, 1, 4, 1, 5, 9, 2, 6};
    int expected[] = {1, 1, 2, 3, 4, 5, 6, 9};
    int first = arr[0];
    AlgoResult r = quick_sort(arr, 8);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(arrays_equal(r.output, expected, 8));
    assert(arr[0] == first);
    free_result(&r);
    PASS("quick: random {3,1,4,1,5,9,2,6} -> {1,1,2,3,4,5,6,9}");
}

void test_quick_single(void) {
    int arr[] = {42};
    AlgoResult r = quick_sort(arr, 1);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(r.output[0] == 42);
    assert(arr[0] == 42);
    free_result(&r);
    PASS("quick: single element {42}");
}

void test_quick_all_same(void) {
    int arr[] = {7, 7, 7, 7};
    int expected[] = {7, 7, 7, 7};
    AlgoResult r = quick_sort(arr, 4);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(arrays_equal(r.output, expected, 4));
    assert(arr[0] == 7);
    free_result(&r);
    PASS("quick: all same {7,7,7,7}");
}


// ==============================================================
//   TESTS: heap_sort
// ==============================================================

void test_heap_already_sorted(void) {
    int arr[] = {1, 2, 3, 4, 5};
    int first = arr[0];
    AlgoResult r = heap_sort(arr, 5);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(is_sorted(r.output, r.outputSize));
    assert(arr[0] == first);
    free_result(&r);
    PASS("heap: already sorted {1,2,3,4,5}");
}

void test_heap_reverse(void) {
    int arr[] = {5, 4, 3, 2, 1};
    int expected[] = {1, 2, 3, 4, 5};
    int first = arr[0];
    AlgoResult r = heap_sort(arr, 5);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(arrays_equal(r.output, expected, 5));
    assert(arr[0] == first);
    free_result(&r);
    PASS("heap: reverse {5,4,3,2,1} -> {1,2,3,4,5}");
}

void test_heap_random(void) {
    int arr[] = {3, 1, 4, 1, 5, 9, 2, 6};
    int expected[] = {1, 1, 2, 3, 4, 5, 6, 9};
    int first = arr[0];
    AlgoResult r = heap_sort(arr, 8);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(arrays_equal(r.output, expected, 8));
    assert(arr[0] == first);
    free_result(&r);
    PASS("heap: random {3,1,4,1,5,9,2,6} -> {1,1,2,3,4,5,6,9}");
}

void test_heap_single(void) {
    int arr[] = {42};
    AlgoResult r = heap_sort(arr, 1);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(r.output[0] == 42);
    assert(arr[0] == 42);
    free_result(&r);
    PASS("heap: single element {42}");
}

void test_heap_all_same(void) {
    int arr[] = {7, 7, 7, 7};
    int expected[] = {7, 7, 7, 7};
    AlgoResult r = heap_sort(arr, 4);
    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(arrays_equal(r.output, expected, 4));
    assert(arr[0] == 7);
    free_result(&r);
    PASS("heap: all same {7,7,7,7}");
}


// ==============================================================
//   BENCHMARK: N=1000 reverse-sorted
//   Saare 7 sorts ek bade array pe chalao aur compare karo.
//   Yahan performance differences clearly dikhenge!
//   O(n^2) sorts slow honge, O(n log n) sorts fast!
// ==============================================================
void test_benchmark_n1000(void) {
    int N = 1000;

    // Reverse sorted array — worst case for bubble/insertion/selection!
    // Quick sort ke liye bhi interesting (randomized pivot se handle hoga)
    int arr[1000];
    for (int i = 0; i < N; i++) arr[i] = N - i;  // {1000, 999, ..., 2, 1}
    int first = arr[0];  // = 1000

    printf("\n  [ Benchmark N=%d reverse-sorted ]\n", N);
    printf("  %-12s  %10s  %12s\n", "Algorithm", "Steps", "Time (ms)");
    printf("  %s\n", "----------------------------------------------");

    // Reference result from merge sort (guaranteed correct)
    AlgoResult ref = merge_sort(arr, N);
    assert(strcmp(ref.status, "SUCCESS") == 0);
    assert(is_sorted(ref.output, N));
    assert(arr[0] == first);  // Original unchanged!
    printf("  %-12s  %10ld  %12.4f\n", "merge",
           ref.steps, ref.time_ns / 1e6);

    // Bubble sort
    AlgoResult bub = bubble_sort(arr, N);
    assert(strcmp(bub.status, "SUCCESS") == 0);
    assert(arrays_equal(bub.output, ref.output, N));
    assert(arr[0] == first);
    printf("  %-12s  %10ld  %12.4f\n", "bubble",
           bub.steps, bub.time_ns / 1e6);
    free_result(&bub);

    // Insertion sort
    AlgoResult ins = insertion_sort(arr, N);
    assert(strcmp(ins.status, "SUCCESS") == 0);
    assert(arrays_equal(ins.output, ref.output, N));
    assert(arr[0] == first);
    printf("  %-12s  %10ld  %12.4f\n", "insertion",
           ins.steps, ins.time_ns / 1e6);
    free_result(&ins);

    // Selection sort
    AlgoResult sel = selection_sort(arr, N);
    assert(strcmp(sel.status, "SUCCESS") == 0);
    assert(arrays_equal(sel.output, ref.output, N));
    assert(arr[0] == first);
    printf("  %-12s  %10ld  %12.4f\n", "selection",
           sel.steps, sel.time_ns / 1e6);
    free_result(&sel);

    // Counting sort (max=1000, well within 100000 limit)
    AlgoResult cnt = counting_sort(arr, N);
    assert(strcmp(cnt.status, "SUCCESS") == 0);
    assert(arrays_equal(cnt.output, ref.output, N));
    assert(arr[0] == first);
    printf("  %-12s  %10ld  %12.4f\n", "counting",
           cnt.steps, cnt.time_ns / 1e6);
    free_result(&cnt);

    // Quick sort
    AlgoResult qck = quick_sort(arr, N);
    assert(strcmp(qck.status, "SUCCESS") == 0);
    assert(arrays_equal(qck.output, ref.output, N));
    assert(arr[0] == first);
    printf("  %-12s  %10ld  %12.4f\n", "quick",
           qck.steps, qck.time_ns / 1e6);
    free_result(&qck);

    // Heap sort
    AlgoResult hp = heap_sort(arr, N);
    assert(strcmp(hp.status, "SUCCESS") == 0);
    assert(arrays_equal(hp.output, ref.output, N));
    assert(arr[0] == first);
    printf("  %-12s  %10ld  %12.4f\n", "heap",
           hp.steps, hp.time_ns / 1e6);
    free_result(&hp);

    // Free reference last
    free_result(&ref);

    printf("\n");
    PASS("benchmark N=1000: all 7 sorts agree on correct result");
}


// ==============================================================
//   MAIN — Unit 2 Test Runner
// ==============================================================
int main(void) {
    printf("\n");
    printf("==============================================\n");
    printf("  SCAE Unit Test 2 -- Sorting Algorithms\n");
    printf("==============================================\n\n");

    // --- Bubble Sort ---
    printf("[ Bubble Sort ]\n");
    test_bubble_already_sorted();
    test_bubble_reverse();
    test_bubble_random();
    test_bubble_single();
    test_bubble_all_same();

    printf("\n");

    // --- Insertion Sort ---
    printf("[ Insertion Sort ]\n");
    test_insertion_already_sorted();
    test_insertion_reverse();
    test_insertion_random();
    test_insertion_single();
    test_insertion_all_same();

    printf("\n");

    // --- Selection Sort ---
    printf("[ Selection Sort ]\n");
    test_selection_already_sorted();
    test_selection_reverse();
    test_selection_random();
    test_selection_single();
    test_selection_all_same();

    printf("\n");

    // --- Counting Sort ---
    printf("[ Counting Sort ]\n");
    test_counting_already_sorted();
    test_counting_reverse();
    test_counting_random();
    test_counting_single();
    test_counting_all_same();
    test_counting_empty();
    test_counting_too_large();

    printf("\n");

    // --- Merge Sort ---
    printf("[ Merge Sort ]\n");
    test_merge_already_sorted();
    test_merge_reverse();
    test_merge_random();
    test_merge_single();
    test_merge_all_same();

    printf("\n");

    // --- Quick Sort ---
    printf("[ Quick Sort ]\n");
    test_quick_already_sorted();
    test_quick_reverse();
    test_quick_random();
    test_quick_single();
    test_quick_all_same();

    printf("\n");

    // --- Heap Sort ---
    printf("[ Heap Sort ]\n");
    test_heap_already_sorted();
    test_heap_reverse();
    test_heap_random();
    test_heap_single();
    test_heap_all_same();

    printf("\n");

    // --- Benchmark ---
    test_benchmark_n1000();

    printf("==============================================\n");
    printf("  All Unit 2 tests passed! (7 Sorting Algorithms)\n");
    printf("==============================================\n\n");

    return 0;
}
