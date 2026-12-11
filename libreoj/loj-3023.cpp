#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;
static int n;
static string s;
static vector<long long> dp[128];
static int sz[128];
static long long C[256][256];

static void dfs(int u) {
    sz[u] = 1;
    dp[u].assign(2, 0);
    dp[u][1] = 1;
    for (int ch = 2 * u; ch <= 2 * u + 1; ch++) {
        if (ch > n) continue;
        dfs(ch);
        int a = sz[u], b = sz[ch];
        vector<long long> pre(b + 1, 0);
        for (int j = 1; j <= b; j++) pre[j] = (pre[j - 1] + dp[ch][j]) % MOD;
        vector<long long> nd(a + b + 1, 0);
        bool lt = (s[ch - 2] == '<');
        for (int i = 1; i <= a; i++) {
            if (dp[u][i] == 0) continue;
            for (int t = 0; t <= b; t++) {
                long long w;
                if (lt) {
                    if (t >= b) continue;
                    w = (pre[b] - pre[t] + MOD) % MOD;
                } else {
                    w = pre[t];
                }
                if (w == 0) continue;
                int k = i + t;
                long long coef = C[k - 1][i - 1] * C[a + b - k][a - i] % MOD;
                nd[k] = (nd[k] + dp[u][i] * w % MOD * coef) % MOD;
            }
        }
        sz[u] += b;
        dp[u].assign(sz[u] + 1, 0);
        for (int k = 1; k <= sz[u]; k++) dp[u][k] = nd[k];
    }
}

int main() {
    if (!(cin >> n)) return 0;
    cin >> s;
    for (int i = 0; i < 256; i++) {
        C[i][0] = C[i][i] = 1;
        for (int j = 1; j < i; j++) C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % MOD;
    }
    dfs(1);
    long long ans = 0;
    for (int k = 1; k <= n; k++) ans = (ans + dp[1][k]) % MOD;
    cout << ans << "\n";
    return 0;
}
