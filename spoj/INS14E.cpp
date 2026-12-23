#include <bits/stdc++.h>
using namespace std;
static int nextInt() {
    int c = getchar_unlocked();
    while (c != '-' && (c < '0' || c > '9')) {
        if (c == EOF) return 0;
        c = getchar_unlocked();
    }
    int sign = 1;
    if (c == '-') { sign = -1; c = getchar_unlocked(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar_unlocked(); }
    return sign * x;
}
int main() {
    int T = nextInt();
    while (T--) {
        int M = nextInt(), N = nextInt();
        size_t tot = (size_t)M * N;
        vector<int> A(tot);
        for (size_t k = 0; k < tot; ++k) A[k] = nextInt();
        vector<long double> dp(tot);
        for (int i = M - 1; i >= 0; --i) {
            for (int j = N - 1; j >= 0; --j) {
                size_t id = (size_t)i * N + j;
                if (i == M - 1 && j == N - 1) {
                    dp[id] = A[id];
                } else {
                    long double mn = 1e100L, mx = -1e100L;
                    if (i + 1 < M) {
                        long double v = dp[(size_t)(i + 1) * N + j];
                        if (v < mn) mn = v; if (v > mx) mx = v;
                    }
                    if (j + 1 < N) {
                        long double v = dp[id + 1];
                        if (v < mn) mn = v; if (v > mx) mx = v;
                    }
                    if (i + 1 < M && j + 1 < N) {
                        long double v = dp[(size_t)(i + 1) * N + j + 1];
                        if (v < mn) mn = v; if (v > mx) mx = v;
                    }
                    dp[id] = (long double)A[id] + (mn + mx) * 0.5L;
                }
            }
        }
        printf("%.6Lf\n", dp[0]);
    }
    return 0;
}
