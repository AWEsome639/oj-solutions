#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 1000000007;
const int N = 505;

int n;
vector<int> G[N];
int sz[N];
ll dp[N][N], g[N], tmp[N];
ll fact[N], invfact[N];

ll modpow(ll a, ll e) {
    ll r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

ll C(int a, int b) {
    if (b < 0 || b > a || a < 0) return 0;
    return fact[a] * invfact[b] % MOD * invfact[a - b] % MOD;
}

const ll INV2 = (MOD + 1) / 2;

void dfs(int u, int fa) {
    dp[u][0] = 1;
    sz[u] = 1;
    for (int v : G[u]) {
        if (v == fa) continue;
        dfs(v, u);
        {
            ll pref = 0;
            for (int i = 0; i <= sz[v]; i++) {
                g[i] = (INV2 * pref + (ll)(sz[v] - i) * dp[v][i]) % MOD;
                pref = (pref + dp[v][i]) % MOD;
            }
        }
        for (int i = 0; i <= sz[u] + sz[v]; i++) tmp[i] = 0;
        for (int i = 0; i < sz[u]; i++) {
            for (int j = 0; j <= sz[v]; j++) {
                ll val = dp[u][i] * g[j] % MOD;
                val = val * C(i + j, i) % MOD;
                val = val * C(sz[u] - 1 - i + sz[v] - j, sz[u] - 1 - i) % MOD;
                tmp[i + j] = (tmp[i + j] + val) % MOD;
            }
        }
        for (int i = 0; i <= sz[u] + sz[v]; i++) dp[u][i] = tmp[i];
        sz[u] += sz[v];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        G[a].push_back(b);
        G[b].push_back(a);
    }
    fact[0] = 1;
    for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[n] = modpow(fact[n], MOD - 2);
    for (int i = n - 1; i >= 0; i--) invfact[i] = invfact[i + 1] * (i + 1) % MOD;

    ll invFact = modpow(fact[n - 1], MOD - 2);
    for (int root = 1; root <= n; root++) {
        for (int i = 1; i <= n; i++)
            for (int j = 0; j <= n; j++) dp[i][j] = 0;
        dfs(root, 0);
        ll ans = dp[root][n - 1] * invFact % MOD;
        cout << ans << (root == n ? '\n' : ' ');
    }
    return 0;
}
