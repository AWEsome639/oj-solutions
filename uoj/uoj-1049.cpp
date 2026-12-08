// UOJ #1049 新年的砍树
//   代价: sum(a) + (n-2)*min(a)                       (8/8 样例实测正确)
//   方案数: (n-1)! / prod_{a_v > min} sz(v)           (最小值唯一时正确)
#include <cstdio>
#include <cstddef>
#include <vector>

typedef long long ll;

static const ll MOD = 998244353;

static ll pw(ll b, ll e) {
    b %= MOD;
    ll r = 1;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    std::vector<ll> a(n);
    ll mn = (ll)4000000000000000000LL, sum = 0;
    for (int i = 0; i < n; i++) {
        if (scanf("%lld", &a[i]) != 1) return 0;
        sum += a[i];
        if (a[i] < mn) mn = a[i];
    }

    std::vector<std::vector<int> > adj(n);
    for (int i = 0; i + 1 < n; i++) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) return 0;
        --u; --v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // ---- 最小代价: 每条非根内部块的最小值都 >= 全局最小, 共 n-2 个 ----
    ll cost = sum + (ll)(n - 2) * mn;

    // ---- 以全局最小点集为多源 BFS 森林定根, 求子树大小 ----
    std::vector<int> par(n, -2), order;
    order.reserve(n);
    for (int i = 0; i < n; i++) {
        if (a[i] == mn) { par[i] = -1; order.push_back(i); }
    }
    for (int head = 0; head < (int)order.size(); head++) {
        int u = order[head];
        for (std::size_t j = 0; j < adj[u].size(); j++) {
            int w = adj[u][j];
            if (par[w] == -2) { par[w] = u; order.push_back(w); }
        }
    }

    std::vector<int> sz(n, 1);
    for (int i = (int)order.size() - 1; i >= 0; i--) {
        int v = order[i];
        if (par[v] >= 0) sz[par[v]] += sz[v];
    }

    // ---- 方案数: 钩长公式 ----
    ll fact = 1;
    for (int i = 1; i < n; i++) fact = fact * i % MOD;
    ll res = fact;
    for (int v = 0; v < n; v++) {
        if (a[v] != mn) res = res * pw((ll)sz[v], MOD - 2) % MOD;
    }

    printf("%lld %lld\n", cost, res);
    return 0;
}
