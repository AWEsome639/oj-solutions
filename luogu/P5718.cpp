// Luogu P5718 - Find the minimum among n integers.
// Input: n on the first line, then n non-negative integers.
// Output: the smallest value. Constraints: n <= 100, 0 <= a_i <= 1000.
#include <cstdio>

int main() {
    int n = 0;
    if (scanf("%d", &n) != 1) return 0;
    int best = 0;
    bool first = true;
    for (int i = 0; i < n; ++i) {
        int a = 0;
        if (scanf("%d", &a) != 1) break;
        if (first || a < best) {
            best = a;
            first = false;
        }
    }
    printf("%d\n", best);
    return 0;
}
