// LOJ 3208 "Gray Code" (CSP-S 2019)
// File IO: read code.in, write code.out. Keep BOTH freopen lines (rule 393).
//
// Algorithm
// ---------
// The recursion in the statement builds the reflected binary Gray code, so the
// k-th element (0-indexed) is  G_n(k) = k ^ (k >> 1).
//
// Proof by induction on n.
//   Base n = 1: k = 0 -> "0", k = 1 -> "1"; the formula gives 0 and 1.
//   Step n -> n+1. For k < 2^n the statement prepends '0', so the value is
//   G_n(k) = k ^ (k >> 1) (bit n is 0, no carry into it).
//   For k = 2^n + j with 0 <= j < 2^n the statement prepends '1' and takes the
//   n-bit code at *reversed* position 2^n - 1 - j. Let c = (2^n - 1) - j, i.e.
//   c_i = 1 - j_i for every bit i. Then
//     bit i of G_n(c) = c_i ^ c_{i+1} = j_i ^ j_{i+1}   (i < n-1)
//     bit n-1 of G_n(c) = c_{n-1} = 1 - j_{n-1}
//   On the other hand, with k = 2^n + j and k >> 1 = 2^{n-1} + (j >> 1),
//     k ^ (k >> 1) = 2^n + ( j ^ (2^{n-1} + (j >> 1)) )
//   whose bit i is j_i ^ j_{i+1} for i < n-1 and j_{n-1} ^ 1 = 1 - j_{n-1}
//   at bit n-1. The two sides agree, so the suffix equals G_n(c) and the
//   prefixed value is exactly 2^n + G_n(c) = k ^ (k >> 1).
//
// Correctness check on the statement samples:
//   n=2, k=3: 3 ^ 1 = 2 = "10"     n=3, k=5: 5 ^ 2 = 7 = "111".
//
// 64-bit care
// -----------
// n <= 64 and k < 2^n, so k can be 2^64 - 1: read it as unsigned long long.
// A signed 64-bit read (or a signed shift) breaks for every k >= 2^63, which is
// the "95%" subtask boundary. Shifting by n-1 <= 63 is legal for unsigned long
// long (no int >> b with b >= 32 anywhere).
//
// Complexity: O(n) time, O(n) space (n <= 64).

#include <cstdio>
#include <cmath>  // no floating point here; kept per the ASCII/cmath rule

int main() {
    // File IO is mandatory for this problem (judgeInfo.fileIo).
    if (freopen("code.in", "r", stdin) == 0) return 0;
    if (freopen("code.out", "w", stdout) == 0) return 0;

    int n;
    unsigned long long k;
    if (scanf("%d %llu", &n, &k) != 2) return 0;

    unsigned long long g = k ^ (k >> 1);  // G_n(k)

    char s[80];
    for (int i = 0; i < n; ++i) {
        int bit = (int)((g >> (n - 1 - i)) & 1ULL);
        s[i] = (char)('0' + bit);
    }
    s[n] = '\0';
    puts(s);
    return 0;
}
