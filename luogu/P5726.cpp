// Luogu P5726 - Scoring.
// Drop exactly one highest and one lowest judge score, average all the rest.
// Print the result with two decimals. Scores are integers from 0 to 10.
#include <cstdio>

int main() {
    int n = 0;
    if (scanf("%d", &n) != 1) return 0;
    int sum = 0;
    int mn = 1000000000, mx = -1000000000;
    for (int i = 0; i < n; ++i) {
        int s = 0;
        if (scanf("%d", &s) != 1) break;
        sum += s;
        if (s < mn) mn = s;
        if (s > mx) mx = s;
    }
    sum -= mn + mx;
    printf("%.2f\n", (double)sum / (n - 2));
    return 0;
}
