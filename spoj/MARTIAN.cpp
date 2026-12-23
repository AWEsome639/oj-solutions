#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 505;
static int a[MAXN][MAXN]; // yeyenum amounts

static char ib[1 << 16];
static int ip = 0, il = 0;

// buffered character reader
static inline int gc() {
    if (ip == il) {
        il = (int)fread(ib, 1, sizeof(ib), stdin);
        ip = 0;
        if (il <= 0) return -1;
    }
    return ib[ip++];
}

static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    int sign = 1;
    if (c == '-') { sign = -1; c = gc(); }
    int v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    return v * sign;
}

int main() {
    static long long dp[MAXN];   // dp for the previous row
    static long long cur[MAXN];  // dp for the current row
    static long long pre[MAXN];  // prefix maximum of dp
    static long long preB[MAXN]; // prefix sums of bloggium in current row
    static int preA[MAXN];       // prefix sums of yeyenum in current row

    while (true) {
        int n = readInt();
        int m = readInt();
        if (n == 0 && m == 0) break;

        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j)
                a[i][j] = readInt();

        // before any row, k = 0..m all give 0
        for (int j = 0; j <= m; ++j) dp[j] = 0;

        for (int i = 0; i < n; ++i) {
            preB[0] = 0;
            for (int j = 0; j < m; ++j) {
                int v = readInt();
                preB[j + 1] = preB[j] + v;
            }
            long long totalB = preB[m];

            preA[0] = 0;
            for (int j = 0; j < m; ++j) preA[j + 1] = preA[j] + a[i][j];

            // k' must not exceed k
            pre[0] = dp[0];
            for (int j = 1; j <= m; ++j) pre[j] = max(pre[j - 1], dp[j]);

            for (int k = 0; k <= m; ++k) {
                long long val = (long long)preA[k] + (totalB - preB[k]);
                cur[k] = val + pre[k];
            }
            for (int k = 0; k <= m; ++k) dp[k] = cur[k];
        }

        long long ans = 0;
        for (int k = 0; k <= m; ++k) ans = max(ans, dp[k]);
        printf("%lld\n", ans);
    }
    return 0;
}
