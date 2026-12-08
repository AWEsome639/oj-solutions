// Luogu P1420 - Longest consecutive run.
// A run is a contiguous block where every next value is the previous plus one.
// Print the length of the longest such block. n <= 10000, a_i <= 1e9.
#include <cstdio>

static int a[10005];

int main() {
    int n = 0;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &a[i]) != 1) a[i] = 0;
    }
    int best = 0, run = 1;
    for (int i = 0; i < n; ++i) {
        if (i > 0 && a[i] == a[i - 1] + 1) {
            ++run;
        } else {
            run = 1;
        }
        if (run > best) best = run;
    }
    printf("%d\n", best);
    return 0;
}
