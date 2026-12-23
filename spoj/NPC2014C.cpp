#include <bits/stdc++.h>
using namespace std;
static const int MOD = 1000000007;
static int ans[1001][101];
static inline int fastRead() {
    int x = 0, c = getchar();
    while (c < '0' || c > '9') c = getchar();
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return x;
}
int main() {
    static int dp[3][101], ndp[3][101];
    dp[0][0] = 1; // length 1: single chicken piece
    for (int len = 1; len <= 1000; ++len) {
        int pref = 0;
        for (int K = 0; K <= 100; ++K) {
            pref += dp[0][K];
            if (pref >= MOD) pref -= MOD;
            ans[len][K] = pref;
        }
        for (int K = 0; K <= 100; ++K) ans[0][K] = 1;
        if (len == 1000) break;
        memset(ndp, 0, sizeof(ndp));
        for (int last = 0; last < 3; ++last) {
            for (int t = 0; t <= 100; ++t) {
                int val = dp[last][t];
                if (!val) continue;
                int &c = ndp[0][t];
                c += val; if (c >= MOD) c -= MOD;
                if (t < 100) {
                    if (last != 1) { int &g = ndp[1][t + 1]; g += val; if (g >= MOD) g -= MOD; }
                    if (last != 2) { int &b = ndp[2][t + 1]; b += val; if (b >= MOD) b -= MOD; }
                }
            }
        }
        memcpy(dp, ndp, sizeof(dp));
    }
    int T = fastRead();
    string out;
    out.reserve((size_t)T * 4);
    for (int i = 0; i < T; ++i) {
        int N = fastRead(), K = fastRead();
        int v = (N >= 0 && N <= 1000 && K >= 0 && K <= 100) ? ans[N][K] : 0;
        out += to_string(v);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
