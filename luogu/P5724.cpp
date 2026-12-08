// Luogu P5724 - Range of a sequence (max minus min).
// Input: n, then n integers; output the difference of extremes.
// Constraints: 1 <= n <= 100, 0 <= a_i <= 1000.
#include <cstdio>

int main() {
    int n = 0;
    if (scanf("%d", &n) != 1) return 0;
    int mn = 1000000000, mx = -1000000000;
    for (int i = 0; i < n; ++i) {
        int a = 0;
        if (scanf("%d", &a) != 1) break;
        if (a < mn) mn = a;
        if (a > mx) mx = a;
    }
    printf("%d\n", mx - mn);
    return 0;
}
