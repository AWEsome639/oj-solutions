#include <bits/stdc++.h>
using namespace std;
static const int MOD = 1000000007;
static const int MAXF = 1000000;
static int fact[MAXF + 1];
static long long countPairs(int N, int M, int v) {
    long long dp[2][2] = {{0, 0}, {0, 0}};
    dp[1][1] = 1;
    for (int b = 9; b >= 0; --b) {
        long long nd[2][2] = {{0, 0}, {0, 0}};
        int nb = (N >> b) & 1, mb = (M >> b) & 1, vb = (v >> b) & 1;
        for (int ti = 0; ti < 2; ++ti) for (int tj = 0; tj < 2; ++tj) {
            long long cur = dp[ti][tj];
            if (!cur) continue;
            int maxi = ti ? nb : 1, maxj = tj ? mb : 1;
            for (int ib = 0; ib <= maxi; ++ib) for (int jb = 0; jb <= maxj; ++jb) {
                if ((ib ^ jb) != vb) continue;
                int nti = ti && (ib == nb), ntj = tj && (jb == mb);
                nd[nti][ntj] += cur;
            }
        }
        memcpy(dp, nd, sizeof(dp));
    }
    return dp[0][0] + dp[0][1] + dp[1][0] + dp[1][1];
}
int main() {
    fact[0] = 1;
    for (int i = 1; i <= MAXF; ++i) fact[i] = (long long)fact[i - 1] * i % MOD;
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int N, M;
        scanf("%d %d", &N, &M);
        long long ans = 1;
        for (int v = 0; v < 1024; ++v) {
            long long c = countPairs(N, M, v);
            if (v <= M) --c;
            if (v <= N) --c;
            if (v == 0) ++c;
            if (c > 1) ans = ans * fact[(int)c] % MOD;
        }
        out += to_string((int)ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
