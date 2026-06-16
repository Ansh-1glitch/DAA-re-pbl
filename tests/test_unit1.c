// ==============================================================
//   test_unit1.c — SCAE Unit Tests: Binary Search + Linear Search
//   Yeh file binary search (iterative + recursive) aur linear
//   search (classic + sentinel) dono ke tests karti hai.
//   Total: 24 tests — 12 binary + 12 linear.
//
//   Framework? Koi nahi! Sirf assert.h aur printf — desi style.
//   Agar assert fail hua toh program crash karega with message.
//   Agar sab pass hua toh end mein "All tests passed!" dikhega.
//
//   Compile karo (Makefile wala target use karo):
//     mingw32-make test
// ==============================================================

#include "../scae.h"
#include <assert.h>


// ==============================================================
//   HELPER MACRO: PASS
//   Test pass hone pe naam print karo — clean output ke liye
//   Macro isliye ki __LINE__ automatically set ho — debug easy!
// ==============================================================
#define PASS(name) printf("[PASS] %s\n", name)


// ==============================================================
//   TESTS: binary_search_iterative
//   6 cases — common edge cases cover karo taaki koi corner
//   case miss na ho. Real bugs aate hain boundaries pe!
// ==============================================================

// --------------------------------------------------------------
// TEST 1: Key middle mein hai
// Sorted array {1,3,5,7,9} — key=5 index 2 pe hai
// Yeh happy path hai — basic correctness check
// --------------------------------------------------------------
void test_iterative_found_middle(void) {
    int arr[] = {1, 3, 5, 7, 9};
    int n = 5;

    AlgoResult r = binary_search_iterative(arr, n, 5);

    // Index 2 hona chahiye (0-indexed)
    assert(r.output[0] == 2);
    // Status "FOUND" hona chahiye
    assert(strcmp(r.status, "FOUND") == 0);

    // Memory free karo — har test ke baad! Leak mat karo!
    // r.output heap pe hai — free na kiya toh memory waste hogi
    // aur test suite mein 12 tests hain — 12 leaks = bura hai!
    free_result(&r);

    PASS("iterative: key found in middle");
}

// --------------------------------------------------------------
// TEST 2: Key pehle position pe hai (index 0)
// Array {2,4,6,8,10} — key=2, index 0 pe
// Edge case: lo=0, hi shifts left — boundary check
// --------------------------------------------------------------
void test_iterative_found_first(void) {
    int arr[] = {2, 4, 6, 8, 10};
    int n = 5;

    AlgoResult r = binary_search_iterative(arr, n, 2);

    assert(r.output[0] == 0);  // Pehla element, index 0
    assert(strcmp(r.status, "FOUND") == 0);

    free_result(&r);  // Heap memory wapas do — good citizen bano!
    PASS("iterative: key found at first position (index 0)");
}

// --------------------------------------------------------------
// TEST 3: Key aakhri position pe hai (index n-1)
// Array {10,20,30,40,50} — key=50, index 4 pe
// Edge case: hi boundary pe — yahan aksar off-by-one bugs aate hain
// --------------------------------------------------------------
void test_iterative_found_last(void) {
    int arr[] = {10, 20, 30, 40, 50};
    int n = 5;

    AlgoResult r = binary_search_iterative(arr, n, 50);

    assert(r.output[0] == n - 1);  // Last index = n-1 = 4
    assert(strcmp(r.status, "FOUND") == 0);

    free_result(&r);
    PASS("iterative: key found at last position (index n-1)");
}

// --------------------------------------------------------------
// TEST 4: Key exist hi nahi karti — NOT_FOUND case
// Array {1,2,3,4,5} — key=99, yeh array mein hai hi nahi
// Output -1 hona chahiye aur status "NOT_FOUND"
// Yeh test ensure karta hai ki "found nahi hua" correctly handle ho
// --------------------------------------------------------------
void test_iterative_not_found(void) {
    int arr[] = {1, 2, 3, 4, 5};
    int n = 5;

    AlgoResult r = binary_search_iterative(arr, n, 99);

    assert(r.output[0] == -1);                     // -1 = not found convention
    assert(strcmp(r.status, "NOT_FOUND") == 0);    // Status bhi sahi hona chahiye

    free_result(&r);
    PASS("iterative: key not found -> output=-1, status=NOT_FOUND");
}

// --------------------------------------------------------------
// TEST 5: Single element array — key match karta hai
// Array {42} — key=42, index 0
// Simplest possible case — lo==hi==mid, ek hi comparison
// Naya developer aksar yeh case miss kar deta hai!
// --------------------------------------------------------------
void test_iterative_single_match(void) {
    int arr[] = {42};
    int n = 1;

    AlgoResult r = binary_search_iterative(arr, n, 42);

    assert(r.output[0] == 0);  // Sirf ek element hai, index 0 hi hoga
    assert(strcmp(r.status, "FOUND") == 0);

    free_result(&r);
    PASS("iterative: single element array, key matches -> index 0");
}

// --------------------------------------------------------------
// TEST 6: Single element array — key match nahi karta
// Array {42} — key=99, yeh 42 nahi hai
// lo>hi ho jata hai pehli iteration ke baad — NOT_FOUND
// --------------------------------------------------------------
void test_iterative_single_no_match(void) {
    int arr[] = {42};
    int n = 1;

    AlgoResult r = binary_search_iterative(arr, n, 99);

    assert(r.output[0] == -1);
    assert(strcmp(r.status, "NOT_FOUND") == 0);

    free_result(&r);
    PASS("iterative: single element array, key no match -> -1");
}


// ==============================================================
//   TESTS: binary_search_recursive
//   Same 6 cases — recursive version ko bhi same spec follow
//   karni chahiye. Interface same hai, internals alag hain.
//   Agar dono same results dete hain toh implementation sahi hai!
// ==============================================================

// --------------------------------------------------------------
// TEST 7: Key middle mein (recursive)
// Same as Test 1 but recursive version ke liye
// --------------------------------------------------------------
void test_recursive_found_middle(void) {
    int arr[] = {1, 3, 5, 7, 9};
    int n = 5;

    AlgoResult r = binary_search_recursive(arr, n, 5);

    assert(r.output[0] == 2);
    assert(strcmp(r.status, "FOUND") == 0);

    free_result(&r);  // Recursive version bhi heap allocate karta hai — free karo!
    PASS("recursive: key found in middle");
}

// --------------------------------------------------------------
// TEST 8: Key pehle position pe (recursive)
// --------------------------------------------------------------
void test_recursive_found_first(void) {
    int arr[] = {2, 4, 6, 8, 10};
    int n = 5;

    AlgoResult r = binary_search_recursive(arr, n, 2);

    assert(r.output[0] == 0);
    assert(strcmp(r.status, "FOUND") == 0);

    free_result(&r);
    PASS("recursive: key found at first position (index 0)");
}

// --------------------------------------------------------------
// TEST 9: Key aakhri position pe (recursive)
// --------------------------------------------------------------
void test_recursive_found_last(void) {
    int arr[] = {10, 20, 30, 40, 50};
    int n = 5;

    AlgoResult r = binary_search_recursive(arr, n, 50);

    assert(r.output[0] == n - 1);
    assert(strcmp(r.status, "FOUND") == 0);

    free_result(&r);
    PASS("recursive: key found at last position (index n-1)");
}

// --------------------------------------------------------------
// TEST 10: Key exist nahi karti (recursive)
// --------------------------------------------------------------
void test_recursive_not_found(void) {
    int arr[] = {1, 2, 3, 4, 5};
    int n = 5;

    AlgoResult r = binary_search_recursive(arr, n, 99);

    assert(r.output[0] == -1);
    assert(strcmp(r.status, "NOT_FOUND") == 0);

    free_result(&r);
    PASS("recursive: key not found -> output=-1, status=NOT_FOUND");
}

// --------------------------------------------------------------
// TEST 11: Single element, key match (recursive)
// Base case check — lo>hi immediately
// --------------------------------------------------------------
void test_recursive_single_match(void) {
    int arr[] = {42};
    int n = 1;

    AlgoResult r = binary_search_recursive(arr, n, 42);

    assert(r.output[0] == 0);
    assert(strcmp(r.status, "FOUND") == 0);

    free_result(&r);
    PASS("recursive: single element array, key matches -> index 0");
}

// --------------------------------------------------------------
// TEST 12: Single element, key no match (recursive)
// Recursive call ke saath lo > hi — base case trigger
// --------------------------------------------------------------
void test_recursive_single_no_match(void) {
    int arr[] = {42};
    int n = 1;

    AlgoResult r = binary_search_recursive(arr, n, 99);

    assert(r.output[0] == -1);
    assert(strcmp(r.status, "NOT_FOUND") == 0);

    free_result(&r);
    PASS("recursive: single element array, key no match -> -1");
}


// ==============================================================
//   TESTS: linear_search
//   Classic left-to-right scan — unsorted arrays pe bhi kaam karta
//   hai. Yeh 6 cases binary search tests jaisi hi hain taaki
//   dono implementations ka behaviour compare kar sako.
// ==============================================================

// --------------------------------------------------------------
// TEST 13: Key middle mein hai (linear)
// Array {10,20,30,40,50} — key=30 index 2 pe
// Linear scan pe 3 comparisons honge (index 0, 1, 2)
// --------------------------------------------------------------
void test_linear_found_middle(void) {
    int arr[] = {10, 20, 30, 40, 50};
    int n = 5;

    AlgoResult r = linear_search(arr, n, 30);

    assert(r.output[0] == 2);
    assert(strcmp(r.status, "FOUND") == 0);
    // steps >= 3 hone chahiye — 3 comparisons minimum
    assert(r.steps >= 3);

    // free_result zaruri hai — heap allocated output free karo!
    // Linear search bhi create_result() use karta hai — same rules
    free_result(&r);
    PASS("linear: key found in middle");
}

// --------------------------------------------------------------
// TEST 14: Key pehle position pe (linear)
// Array {5,15,25,35,45} — key=5, index 0 pe
// Best case linear search — sirf 1 comparison!
// --------------------------------------------------------------
void test_linear_found_first(void) {
    int arr[] = {5, 15, 25, 35, 45};
    int n = 5;

    AlgoResult r = linear_search(arr, n, 5);

    assert(r.output[0] == 0);
    assert(strcmp(r.status, "FOUND") == 0);

    free_result(&r);
    PASS("linear: key found at first position (index 0)");
}

// --------------------------------------------------------------
// TEST 15: Key aakhri position pe (linear)
// Array {3,6,9,12,15} — key=15, index 4 pe
// Worst case found — n comparisons, last pe milti hai
// --------------------------------------------------------------
void test_linear_found_last(void) {
    int arr[] = {3, 6, 9, 12, 15};
    int n = 5;

    AlgoResult r = linear_search(arr, n, 15);

    assert(r.output[0] == n - 1);
    assert(strcmp(r.status, "FOUND") == 0);

    free_result(&r);
    PASS("linear: key found at last position (index n-1)");
}

// --------------------------------------------------------------
// TEST 16: Key exist nahi karti (linear)
// Array {2,4,6,8,10} — key=7, yeh array mein hai hi nahi
// Poora array scan hoga — n steps, phir NOT_FOUND
// --------------------------------------------------------------
void test_linear_not_found(void) {
    int arr[] = {2, 4, 6, 8, 10};
    int n = 5;

    AlgoResult r = linear_search(arr, n, 7);

    assert(r.output[0] == -1);
    assert(strcmp(r.status, "NOT_FOUND") == 0);

    free_result(&r);
    PASS("linear: key not found -> output=-1, status=NOT_FOUND");
}

// --------------------------------------------------------------
// TEST 17: Single element, key match (linear)
// Array {99} — key=99, index 0
// Loop pehli baar hi match karega — 1 step
// --------------------------------------------------------------
void test_linear_single_match(void) {
    int arr[] = {99};
    int n = 1;

    AlgoResult r = linear_search(arr, n, 99);

    assert(r.output[0] == 0);
    assert(strcmp(r.status, "FOUND") == 0);

    free_result(&r);
    PASS("linear: single element array, key matches -> index 0");
}

// --------------------------------------------------------------
// TEST 18: Single element, key no match (linear)
// Array {99} — key=7, match nahi hoga
// Loop ek baar chalega, match nahi — NOT_FOUND
// --------------------------------------------------------------
void test_linear_single_no_match(void) {
    int arr[] = {99};
    int n = 1;

    AlgoResult r = linear_search(arr, n, 7);

    assert(r.output[0] == -1);
    assert(strcmp(r.status, "NOT_FOUND") == 0);

    free_result(&r);
    PASS("linear: single element array, key no match -> -1");
}


// ==============================================================
//   TESTS: linear_search_sentinel
//   Sentinel version ko same 6 cases test karo — result same
//   hona chahiye, sirf internally ek less comparison per step.
//   EXTRA CHECK: array restore hua ya nahi — sentinel test mein
//   yeh verify karna important hai!
// ==============================================================

// --------------------------------------------------------------
// TEST 19: Key middle mein (sentinel)
// Array {10,20,30,40,50} — key=30 index 2 pe
// Sentinel pe arr[4]=30 temporarily set hoga — loop index 2 pe rukegi
// i < n-1 (2 < 4) toh real find confirm
// --------------------------------------------------------------
void test_sentinel_found_middle(void) {
    int arr[] = {10, 20, 30, 40, 50};
    int n = 5;

    AlgoResult r = linear_search_sentinel(arr, n, 30);

    assert(r.output[0] == 2);
    assert(strcmp(r.status, "FOUND") == 0);
    // ARRAY RESTORE CHECK: function ke baad arr[4] wapas 50 hona chahiye!
    // Agar nahi hua toh sentinel ne data corrupt kar diya — bahut bura!
    assert(arr[4] == 50);

    // free karo — sentinel version bhi heap allocate karta hai
    free_result(&r);
    PASS("sentinel: key found in middle + array restored");
}

// --------------------------------------------------------------
// TEST 20: Key pehle position pe (sentinel)
// Array {5,15,25,35,45} — key=5 index 0 pe
// i=0 pe hi match, i < n-1 (0 < 4) — real find
// --------------------------------------------------------------
void test_sentinel_found_first(void) {
    int arr[] = {5, 15, 25, 35, 45};
    int n = 5;

    AlgoResult r = linear_search_sentinel(arr, n, 5);

    assert(r.output[0] == 0);
    assert(strcmp(r.status, "FOUND") == 0);
    assert(arr[4] == 45);  // Array restore check

    free_result(&r);
    PASS("sentinel: key found at first position (index 0) + array restored");
}

// --------------------------------------------------------------
// TEST 21: Key genuinely last position pe (sentinel)
// Array {3,6,9,12,15} — key=15, genuinely arr[4]=15
// Yeh TRICKY case hai! Sentinel bhi 15 set karta hai —
// lekin last_val bhi 15 tha! Case B: i==n-1 AND last_val==key
// Correctly FOUND hona chahiye, NOT_FOUND nahi!
// --------------------------------------------------------------
void test_sentinel_found_last(void) {
    int arr[] = {3, 6, 9, 12, 15};
    int n = 5;

    AlgoResult r = linear_search_sentinel(arr, n, 15);

    // Yeh index n-1 (=4) pe genuinely hai — FOUND with correct index
    assert(r.output[0] == n - 1);
    assert(strcmp(r.status, "FOUND") == 0);
    assert(arr[4] == 15);  // Original value restore hua

    free_result(&r);
    PASS("sentinel: key at last index (tricky Case B) -> FOUND correctly");
}

// --------------------------------------------------------------
// TEST 22: Key exist nahi karti (sentinel)
// Array {2,4,6,8,10} — key=7
// Sentinel arr[4]=7 temporarily, loop i=4 pe rukegi
// i==n-1 (4==4) AND last_val(10) != key(7) — Case C: NOT_FOUND
// --------------------------------------------------------------
void test_sentinel_not_found(void) {
    int arr[] = {2, 4, 6, 8, 10};
    int n = 5;

    AlgoResult r = linear_search_sentinel(arr, n, 7);

    assert(r.output[0] == -1);
    assert(strcmp(r.status, "NOT_FOUND") == 0);
    // Array restore check — 10 wapas hona chahiye arr[4] pe
    assert(arr[4] == 10);

    free_result(&r);
    PASS("sentinel: key not found (Case C) -> -1, array restored");
}

// --------------------------------------------------------------
// TEST 23: Single element, key match (sentinel)
// Array {42}, n=1 — key=42
// last_val = arr[0] = 42, sentinel sets arr[0] = 42 (same value!)
// i=0 pe match, i < n-1? (0 < 0 = FALSE)
// last_val == key? (42 == 42 = TRUE) — Case B: FOUND at index 0
// --------------------------------------------------------------
void test_sentinel_single_match(void) {
    int arr[] = {42};
    int n = 1;

    AlgoResult r = linear_search_sentinel(arr, n, 42);

    assert(r.output[0] == 0);
    assert(strcmp(r.status, "FOUND") == 0);
    assert(arr[0] == 42);  // Restore check

    free_result(&r);
    PASS("sentinel: single element match (Case B edge) -> index 0");
}

// --------------------------------------------------------------
// TEST 24: Single element, key no match (sentinel)
// Array {42}, n=1 — key=99
// last_val = 42, sentinel sets arr[0] = 99
// i=0 pe match (sentinel hit), restore arr[0]=42
// i==n-1 (0==0) AND last_val(42) != key(99) — Case C: NOT_FOUND
// --------------------------------------------------------------
void test_sentinel_single_no_match(void) {
    int arr[] = {42};
    int n = 1;

    AlgoResult r = linear_search_sentinel(arr, n, 99);

    assert(r.output[0] == -1);
    assert(strcmp(r.status, "NOT_FOUND") == 0);
    assert(arr[0] == 42);  // 42 wapas hona chahiye — 99 nahi

    free_result(&r);
    PASS("sentinel: single element no match (Case C) -> -1, array restored");
}


// ==============================================================
//   TESTS: tower_hanoi
//   5 cases — correctness aur edge cases. n=2 ke liye saare
//   3 moves manually verify kiye hain — koi bhi wrong sequence
//   assert se pakad lenge!
// ==============================================================

// --------------------------------------------------------------
// TEST 25: n=1 — simplest case
// Sirf 1 disk, sirf 1 move: A(0) → C(2)
// output[0]=0 (src=A), output[1]=2 (dst=C), steps=1
// --------------------------------------------------------------
void test_hanoi_n1(void) {
    AlgoResult r = tower_hanoi(1);

    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(r.steps == 1);            // 2^1 - 1 = 1 move
    assert(r.outputSize == 2);       // 1 move * 2 ints = 2 elements
    assert(r.output[0] == 0);        // src = A = 0
    assert(r.output[1] == 2);        // dst = C = 2

    free_result(&r);  // 2 ints free karo — chhota hai par leak mat karo!
    PASS("hanoi n=1: 1 move A->C, steps=1");
}

// --------------------------------------------------------------
// TEST 26: n=2 — ALL 3 moves verify karo
// 3 moves hone chahiye: A→C, A→B, C→B
// Encoding: A=0, B=1, C=2
// Move 0: output[0]=0(A), output[1]=2(C)  → A→C  (small disk)
// Move 1: output[2]=0(A), output[3]=1(B)  → A→B  (big disk)
// Move 2: output[4]=2(C), output[5]=1(B)  → C→B  (small disk)
// Yeh standard Hanoi solution hai — manually verify karna zaruri
// hai taaki array layout ka koi bug pakda ja sake!
// --------------------------------------------------------------
void test_hanoi_n2(void) {
    AlgoResult r = tower_hanoi(2);

    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(r.steps == 3);       // 2^2 - 1 = 3 moves
    assert(r.outputSize == 6);  // 3 moves * 2 ints = 6 elements

    // Move 0: A(0) → B(1)  — chhoti disk pehle B pe jati hai
    // Kyunki badi disk ko C pe rakhna hai, B helper banega
    assert(r.output[0] == 0 && r.output[1] == 1);
    // Move 1: A(0) → C(2)  — badi disk seedha destination pe
    assert(r.output[2] == 0 && r.output[3] == 2);
    // Move 2: B(1) → C(2)  — chhoti disk badi ke upar C pe
    assert(r.output[4] == 1 && r.output[5] == 2);

    free_result(&r);  // 6 ints ka array free karo
    PASS("hanoi n=2: 3 moves verified (A->B, A->C, B->C), steps=3");
}

// --------------------------------------------------------------
// TEST 27: n=3 — count aur steps verify karo
// 7 moves hone chahiye — manually verify karna impractical hai
// toh sirf count check karo: 2^3 - 1 = 7
// --------------------------------------------------------------
void test_hanoi_n3(void) {
    AlgoResult r = tower_hanoi(3);

    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(r.steps == 7);        // 2^3 - 1 = 7
    assert(r.outputSize == 14);  // 7 moves * 2 = 14 elements

    free_result(&r);  // 14 ints — free karo warna leak!
    PASS("hanoi n=3: 7 moves, steps=7, outputSize=14");
}

// --------------------------------------------------------------
// TEST 28: n=0 — edge case: koi disk nahi
// Koi move nahi, steps=0, outputSize=0, status="SUCCESS"
// Function gracefully handle kare — crash nahi hona chahiye
// --------------------------------------------------------------
void test_hanoi_n0(void) {
    AlgoResult r = tower_hanoi(0);

    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(r.steps == 0);       // Koi move nahi
    assert(r.outputSize == 0);  // Empty output
    // r.output NULL ho sakta hai — free_result handle kar leta hai

    free_result(&r);  // NULL output pe bhi safe hai free_result
    PASS("hanoi n=0: no moves, steps=0, status=SUCCESS");
}

// --------------------------------------------------------------
// TEST 29: n=21 — TOO_LARGE edge case
// 2^21 = 2M+ moves → ~16MB output array — bahut zyada!
// Function ne "TOO_LARGE" return karna chahiye, malloc nahi karna
// --------------------------------------------------------------
void test_hanoi_too_large(void) {
    AlgoResult r = tower_hanoi(21);

    assert(strcmp(r.status, "TOO_LARGE") == 0);
    assert(r.outputSize == 0);  // Koi allocation nahi hui hogi
    assert(r.steps == 0);       // Kuch kiya hi nahi

    free_result(&r);  // Safe call — output NULL hai
    PASS("hanoi n=21: status=TOO_LARGE, no allocation");
}


// ==============================================================
//   TESTS: fibonacci_naive
//   5 cases — base cases, known values, aur TOO_LARGE guard.
//   Naive bahut slow hai n=30+ pe — isliye alag se measure karo!
// ==============================================================

// --------------------------------------------------------------
// TEST 30: n=0 — base case (naive)
// fib(0) = 0 — mathematical definition, seedha return hona chahiye
// --------------------------------------------------------------
void test_fib_naive_n0(void) {
    AlgoResult r = fibonacci_naive(0);

    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(r.output[0] == 0);  // fib(0) = 0
    assert(r.steps >= 1);      // Kam se kam ek call toh hogi!

    free_result(&r);
    PASS("fib_naive n=0: output=0");
}

// --------------------------------------------------------------
// TEST 31: n=1 — base case (naive)
// fib(1) = 1 — dusra base case
// --------------------------------------------------------------
void test_fib_naive_n1(void) {
    AlgoResult r = fibonacci_naive(1);

    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(r.output[0] == 1);  // fib(1) = 1
    assert(r.steps >= 1);

    free_result(&r);
    PASS("fib_naive n=1: output=1");
}

// --------------------------------------------------------------
// TEST 32: n=5 — small value (naive)
// fib(5) = 0,1,1,2,3,5 — 5 hona chahiye
// Steps bohot zyada honge even for n=5 kyunki overlapping subproblems!
// --------------------------------------------------------------
void test_fib_naive_n5(void) {
    AlgoResult r = fibonacci_naive(5);

    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(r.output[0] == 5);  // fib(5) = 5
    assert(r.steps >= 1);

    free_result(&r);
    PASS("fib_naive n=5: output=5");
}

// --------------------------------------------------------------
// TEST 33: n=10 — medium value (naive)
// fib(10) = 55
// Steps ≈ 177 — already 177 calls for just the 10th number!
// --------------------------------------------------------------
void test_fib_naive_n10(void) {
    AlgoResult r = fibonacci_naive(10);

    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(r.output[0] == 55);  // fib(10) = 55
    assert(r.steps >= 1);

    free_result(&r);
    PASS("fib_naive n=10: output=55");
}

// --------------------------------------------------------------
// TEST 34: n=41 — TOO_LARGE guard (naive)
// n > 40 pe function ne refuse karna chahiye
// fib(41) pe 2^41 calls = ~2 TRILLION — no way! 😱
// --------------------------------------------------------------
void test_fib_naive_too_large(void) {
    AlgoResult r = fibonacci_naive(41);

    assert(strcmp(r.status, "TOO_LARGE") == 0);
    assert(r.outputSize == 0);  // Koi computation nahi hui

    free_result(&r);
    PASS("fib_naive n=41: status=TOO_LARGE");
}


// ==============================================================
//   TESTS: fibonacci_memo
//   6 cases + special wow test. Memo bahut fast hai —
//   steps EXACTLY n hone chahiye (n unique computations).
// ==============================================================

// --------------------------------------------------------------
// TEST 35: n=0 — base case (memo)
// --------------------------------------------------------------
void test_fib_memo_n0(void) {
    AlgoResult r = fibonacci_memo(0);

    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(r.output[0] == 0);

    free_result(&r);
    PASS("fib_memo n=0: output=0");
}

// --------------------------------------------------------------
// TEST 36: n=1 — base case (memo)
// --------------------------------------------------------------
void test_fib_memo_n1(void) {
    AlgoResult r = fibonacci_memo(1);

    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(r.output[0] == 1);

    free_result(&r);
    PASS("fib_memo n=1: output=1");
}

// --------------------------------------------------------------
// TEST 37: n=5 — small value (memo)
// fib(5) = 5, steps <= 5 (sirf unique computations)
// --------------------------------------------------------------
void test_fib_memo_n5(void) {
    AlgoResult r = fibonacci_memo(5);

    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(r.output[0] == 5);

    free_result(&r);
    PASS("fib_memo n=5: output=5");
}

// --------------------------------------------------------------
// TEST 38: n=10 — steps exactly 9 (memo)
// fib(10) = 55, aur sirf 9 unique computations hone chahiye
// (fib(2) through fib(10) = 9 actual computations;
//  fib(0) aur fib(1) base cases hain, step count nahi hota)
// --------------------------------------------------------------
void test_fib_memo_n10(void) {
    AlgoResult r = fibonacci_memo(10);

    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(r.output[0] == 55);   // fib(10) = 55
    assert(r.steps == 9);        // fib(2)..fib(10) = 9 cache misses

    free_result(&r);
    PASS("fib_memo n=10: output=55, steps=9 (only unique computations)");
}

// --------------------------------------------------------------
// TEST 39: n=20 — larger value (memo)
// fib(20) = 6765
// --------------------------------------------------------------
void test_fib_memo_n20(void) {
    AlgoResult r = fibonacci_memo(20);

    assert(strcmp(r.status, "SUCCESS") == 0);
    assert(r.output[0] == 6765);  // fib(20) = 6765

    free_result(&r);
    PASS("fib_memo n=20: output=6765");
}

// --------------------------------------------------------------
// TEST 40: n=81 — TOO_LARGE guard (memo)
// n > 80 pe refuse karo
// --------------------------------------------------------------
void test_fib_memo_too_large(void) {
    AlgoResult r = fibonacci_memo(81);

    assert(strcmp(r.status, "TOO_LARGE") == 0);
    assert(r.outputSize == 0);

    free_result(&r);
    PASS("fib_memo n=81: status=TOO_LARGE");
}

// --------------------------------------------------------------
// TEST 41: WOW FACTOR — naive vs memo on fib(30)
// Same answer, DRAMATICALLY different step count!
// fib(30) = 832040
// naive steps ≈ 2,692,537  (over 2.6 million calls!)
// memo  steps = 29         (sirf 29 unique computations)
// Speedup ≈ 90,000x — MEMOIZATION KI SHAKTI! 💪
// Yeh wala test dikhaata hai ki algorithms matter karte hain —
// same problem, same answer, ek slow ek blazing fast!
// --------------------------------------------------------------
void test_fib_naive_vs_memo(void) {
    AlgoResult naive = fibonacci_naive(30);
    AlgoResult memo  = fibonacci_memo(30);

    // Dono ka answer same hona chahiye — fib(30) = 832040
    assert(naive.output[0] == memo.output[0]);
    assert(naive.output[0] == 832040);

    // Memo bahut kam steps mein kaam karta hai
    assert(memo.steps < naive.steps);

    long speedup = naive.steps - memo.steps;
    printf("[PASS] fib(30): naive vs memo — memo wins by %ld steps!\n", speedup);

    free_result(&naive);
    free_result(&memo);
}


// ==============================================================
//   MAIN — Test runner
//   Saare test functions yahan call karte hain — ek ek karke.
//   Koi framework nahi, koi magic nahi — simple aur seedha!
// ==============================================================
int main(void) {
    printf("\n");
    printf("==============================================\n");
    printf("  SCAE Unit Test 1 — Binary + Linear + Hanoi\n");
    printf("==============================================\n\n");

    // --- Binary Search: Iterative ---
    printf("[ Iterative Binary Search ]\n");
    test_iterative_found_middle();
    test_iterative_found_first();
    test_iterative_found_last();
    test_iterative_not_found();
    test_iterative_single_match();
    test_iterative_single_no_match();

    printf("\n");

    // --- Binary Search: Recursive ---
    printf("[ Recursive Binary Search ]\n");
    test_recursive_found_middle();
    test_recursive_found_first();
    test_recursive_found_last();
    test_recursive_not_found();
    test_recursive_single_match();
    test_recursive_single_no_match();

    printf("\n");

    // --- Linear Search: Classic ---
    printf("[ Linear Search (Classic) ]\n");
    test_linear_found_middle();
    test_linear_found_first();
    test_linear_found_last();
    test_linear_not_found();
    test_linear_single_match();
    test_linear_single_no_match();

    printf("\n");

    // --- Linear Search: Sentinel ---
    printf("[ Linear Search (Sentinel Optimization) ]\n");
    test_sentinel_found_middle();
    test_sentinel_found_first();
    test_sentinel_found_last();
    test_sentinel_not_found();
    test_sentinel_single_match();
    test_sentinel_single_no_match();

    printf("\n");

    // --- Tower of Hanoi ---
    printf("[ Tower of Hanoi ]\n");
    test_hanoi_n1();
    test_hanoi_n2();
    test_hanoi_n3();
    test_hanoi_n0();
    test_hanoi_too_large();

    printf("\n");

    // --- Fibonacci ---
    printf("[ Fibonacci — Naive O(2^n) ]\n");
    test_fib_naive_n0();
    test_fib_naive_n1();
    test_fib_naive_n5();
    test_fib_naive_n10();
    test_fib_naive_too_large();

    printf("\n");

    printf("[ Fibonacci — Memoized O(n) ]\n");
    test_fib_memo_n0();
    test_fib_memo_n1();
    test_fib_memo_n5();
    test_fib_memo_n10();
    test_fib_memo_n20();
    test_fib_memo_too_large();

    printf("\n");

    printf("[ Fibonacci — Naive vs Memo Showdown (fib(30)) ]\n");
    test_fib_naive_vs_memo();

    // Agar koi assert fail hota toh yahan tak aate hi nahi!
    // Toh agar yeh line print hui — sab 41 tests theek hain!
    printf("\n==============================================\n");
    printf("  All Unit 1 tests passed! (Binary + Linear Search + Tower of Hanoi + Fibonacci)\n");
    printf("==============================================\n\n");

    return 0;
}
