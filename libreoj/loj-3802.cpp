#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;
int N;
vector<vector<pair<int,int>>> adj;
vector<vector<long long>> f;
vector<int> siz;
long long fac[1005], ifac[1005];

long long modpow(long long a, long long e) {
    long long r = 1; a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD; e >>= 1;
    }
    return r;
}

long long C(int n, int k) {
    if (k < 0 || k > n) return 0;
    return fac[n] * ifac[k] % MOD * ifac[n - k] % MOD;
}

void dfs(int u, int p) {
    siz[u] = 1;
    f[u].assign(N + 2, 0);
    f[u][1] = 1;
    for (size_t e = 0; e < adj[u].size(); ++e) {
        int v = adj[u][e].first, d = adj[u][e].second;
        if (v == p) continue;
        dfs(v, u);
        int sa = siz[u], sb = siz[v], sc = sa + sb;
        vector<long long> preV(sb + 2, 0), g(sc + 2, 0);
        for (int k = 1; k <= sb; ++k) preV[k] = (preV[k - 1] + f[v][k]) % MOD;
        long long totalY = preV[sb];
        if (d == 0) { // u before v: v must be right of u, b > L
            for (int c = 1; c <= sc; ++c) {
                long long sum = 0;
                for (int a = 1; a <= min(c, sa); ++a) {
                    int L = c - a;
                    if (L < 0 || L > sb) continue;
                    long long suf = (totalY - preV[L] + MOD) % MOD;
                    long long cur = C(c - 1, a - 1) * C(sc - c, sa - a) % MOD;
                    cur = cur * f[u][a] % MOD * suf % MOD;
                    sum = (sum + cur) % MOD;
                }
                g[c] = sum;
            }
        } else { // v before u: v left of u, b <= L
            for (int c = 1; c <= sc; ++c) {
                long long sum = 0;
                for (int a = 1; a <= min(c, sa); ++a) {
                    int L = c - a;
                    if (L < 0 || L > sb) continue;
                    long long cur = C(c - 1, a - 1) * C(sc - c, sa - a) % MOD;
                    cur = cur * f[u][a] % MOD * preV[L] % MOD;
                    sum = (sum + cur) % MOD;
                }
                g[c] = sum;
            }
        }
        for (int k = 1; k <= sc; ++k) f[u][k] = g[k];
        siz[u] = sc;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    fac[0] = 1;
    for (int i = 1; i <= 1001; ++i) fac[i] = fac[i - 1] * i % MOD;
    ifac[1001] = modpow(fac[1001], MOD - 2);
    for (int i = 1000; i >= 0; --i) ifac[i] = ifac[i + 1] * (i + 1) % MOD;
    int T; cin >> T;
    while (T--) {
        cin >> N;
        adj.assign(N + 1, {});
        f.assign(N + 1, {});
        siz.assign(N + 1, 0);
        for (int i = 0; i < N - 1; ++i) {
            int a, b; string s;
            cin >> a >> s >> b;
            if (s[0] == '<') {
                adj[a].push_back({b, 0});
                adj[b].push_back({a, 1});
            } else {
                adj[a].push_back({b, 1});
                adj[b].push_back({a, 0});
            }
        }
        dfs(0, -1);
        long long ans = 0;
        for (int k = 1; k <= N; ++k) ans = (ans + f[0][k]) % MOD;
        cout << ans << '\n';
    }
    return 0;
}
// Time: O(n^2), Memory: O(n^2)
