#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static int n;
static int *head_, *to_, *nxt_, ecnt;
static inline void addEdge(int u, int v) {
    to_[ecnt] = v; nxt_[ecnt] = head_[u]; head_[u] = ecnt++;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    head_ = (int*)malloc(sizeof(int) * (n + 1));
    to_ = (int*)malloc(sizeof(int) * (2 * (n > 1 ? n - 1 : 1) + 2));
    nxt_ = (int*)malloc(sizeof(int) * (2 * (n > 1 ? n - 1 : 1) + 2));
    for (int i = 1; i <= n; ++i) head_[i] = -1;
    ecnt = 0;
    for (int i = 0; i < n - 1; ++i) {
        int a, b;
        if (scanf("%d %d", &a, &b) != 2) return 0;
        addEdge(a, b); addEdge(b, a);
    }
    vector<int> par(n + 1, 0), sz(n + 1, 0), depth(n + 1, 0), down(n + 1, 0), up(n + 1, 0);
    vector<int> order; order.reserve(n);
    vector<int> stk; stk.reserve(n);
    stk.push_back(1); par[1] = 0;
    while (!stk.empty()) {
        int u = stk.back(); stk.pop_back();
        order.push_back(u);
        for (int e = head_[u]; e != -1; e = nxt_[e]) {
            int v = to_[e];
            if (v == par[u]) continue;
            par[v] = u;
            depth[v] = depth[u] + 1;
            stk.push_back(v);
        }
    }
    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        sz[u] = 1;
        int best = 0;
        for (int e = head_[u]; e != -1; e = nxt_[e]) {
            int v = to_[e];
            if (par[v] != u) continue;
            sz[u] += sz[v];
            if (down[v] + 1 > best) best = down[v] + 1;
        }
        down[u] = best;
    }
    vector<ll> sumDist(n + 1, 0);
    ll sd1 = 0;
    for (int u = 1; u <= n; ++u) sd1 += depth[u];
    sumDist[1] = sd1;
    up[1] = 0;
    for (int idx = 0; idx < n; ++idx) {
        int u = order[idx];
        int best1 = -1, best2 = -1, bestChild = -1;
        for (int e = head_[u]; e != -1; e = nxt_[e]) {
            int v = to_[e];
            if (par[v] != u) continue;
            int val = down[v] + 1;
            if (val > best1) { best2 = best1; best1 = val; bestChild = v; }
            else if (val > best2) best2 = val;
        }
        for (int e = head_[u]; e != -1; e = nxt_[e]) {
            int v = to_[e];
            if (par[v] != u) continue;
            int sib = (v == bestChild) ? best2 : best1;
            int base = up[u] > sib ? up[u] : sib;
            up[v] = base + 1;
            sumDist[v] = sumDist[u] - sz[v] + (ll)(n - sz[v]);
        }
    }
    string out;
    out.reserve((size_t)n * 12);
    char buf[32];
    for (int u = 1; u <= n; ++u) {
        int maxB = 0, branchDist = 0;
        if (par[u] != 0) {
            int comp = n - sz[u];
            if (comp > maxB) { maxB = comp; branchDist = up[u]; }
        }
        for (int e = head_[u]; e != -1; e = nxt_[e]) {
            int v = to_[e];
            if (par[v] != u) continue;
            int comp = sz[v];
            if (comp > maxB) { maxB = comp; branchDist = down[v] + 1; }
        }
        if (2 * maxB > n) {
            out += "-1\n";
        } else {
            int ecc = down[u] > up[u] ? down[u] : up[u];
            int save = ecc;
            if ((n % 2 == 0) && maxB == n / 2) save = branchDist;
            ll ans = 2LL * sumDist[u] - save;
            int len = snprintf(buf, sizeof(buf), "%lld\n", ans);
            out.append(buf, len);
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
