#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
static const ll INF = (ll)4e18;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<ll> d(n + 1), c(n + 1);
    for (int i = 1; i <= n; i++) scanf("%lld", &d[i]);
    for (int i = 1; i <= n; i++) scanf("%lld", &c[i]);
    vector<int> head(n + 2, 0), nxt(2 * (n - 1) + 3, 0), to(2 * (n - 1) + 3, 0);
    int ec = 1;
    auto addEdge = [&](int u, int v) { to[ec] = v; nxt[ec] = head[u]; head[u] = ec++; };
    for (int i = 0; i < n - 1; i++) {
        int u, v; scanf("%d %d", &u, &v);
        addEdge(u, v); addEdge(v, u);
    }
    // iterative DFS order
    vector<int> par(n + 1, 0), order;
    order.reserve(n);
    vector<int> stk; stk.push_back(1); par[1] = -1;
    while (!stk.empty()) {
        int u = stk.back(); stk.pop_back();
        order.push_back(u);
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == par[u]) continue;
            par[v] = u;
            stk.push_back(v);
        }
    }
    // children lists via CSRs
    vector<int> cnt(n + 2, 0), cstart(n + 2, 0);
    for (int i = 2; i <= n; i++) cnt[par[i]]++;
    for (int i = 1; i <= n; i++) cstart[i + 1] = cstart[i] + cnt[i];
    vector<int> children(n + 1, 0);
    {
        vector<int> cur(cstart.begin(), cstart.end());
        for (int i = 2; i <= n; i++) children[cur[par[i]]++] = i;
    }
    // process reverse order
    vector<ll> costA(n + 1, 0);
    vector<vector<ll>> costB(n + 1, vector<ll>(6, 0));
    vector<ll> dp, ndp;
    bool allEq = true;
    for (int i = 2; i <= n; i++) if (c[i] != c[1]) { allEq = false; break; }
    ll cEq = c[1];
    vector<pair<ll,int>> gains;
    vector<ll> gainPref;
    for (int oi = n - 1; oi >= 0; oi--) {
        int v = order[oi];
        ll cv = c[v];
        if (allEq) {
            // fast path: all c equal -> pick k children with smallest (costA-costB)
            int deg = cstart[v + 1] - cstart[v];
            ll base = 0;
            gains.clear();
            gains.reserve(deg);
            for (int i = cstart[v]; i < cstart[v + 1]; i++) {
                int u = children[i];
                ll ca = costA[u];
                ll cb = costB[u][(int)min<size_t>(cv, 5)];
                base += cb;
                gains.push_back(make_pair(ca - cb, u));
            }
            sort(gains.begin(), gains.end());
            gainPref.assign(deg + 1, 0);
            for (int k = 1; k <= deg; k++) gainPref[k] = gainPref[k - 1] + gains[k - 1].first;
            for (int e = 0; e <= 5; e++) {
                ll best = INF;
                for (int k = 0; k <= deg; k++) {
                    ll need = d[v] - (ll)e - (ll)k * cEq;
                    ll extra = need > 0 ? need : 0;
                    ll val = base + gainPref[k] + extra;
                    if (val < best) best = val;
                }
                if (e == 0) costA[v] = best;
                costB[v][e] = best;
            }
            continue;
        }
        // knapsack: j = min(sum c before, cap)
        int cap = 0;
        for (int i = cstart[v]; i < cstart[v + 1]; i++) {
            int u = children[i];
            cap += (int)min(c[u], (ll)5);
        }
        dp.assign(cap + 1, INF);
        dp[0] = 0;
        for (int i = cstart[v]; i < cstart[v + 1]; i++) {
            int u = children[i];
            int cu = (int)c[u];
            ll costAfter = costB[u][min<size_t>(cv, 5)];
            ndp.assign(cap + 1, INF);
            for (int j = 0; j <= cap; j++) {
                if (dp[j] >= INF) continue;
                // u after v
                if (dp[j] + costAfter < ndp[j]) ndp[j] = dp[j] + costAfter;
                // u before v
                int nj = min(j + cu, cap);
                if (dp[j] + costA[u] < ndp[nj]) ndp[nj] = dp[j] + costA[u];
            }
            dp.swap(ndp);
        }
        for (int e = 0; e <= 5; e++) {
            ll best = INF;
            for (int j = 0; j <= cap; j++) {
                if (dp[j] >= INF) continue;
                ll need = d[v] - (ll)e - j;
                ll extra = need > 0 ? need : 0;
                // careful when j capped: if capped, actual sum >= cap; need may be overestimated
                if (j == cap && cap > 0) {
                    // sum could be larger than cap; then energy is at least cap
                    // max(0, d-e-j) <= max(0, d-e-cap) is an overestimate of cost, but sum>=cap so cost <= that
                }
                ll val = dp[j] + extra;
                if (val < best) best = val;
            }
            if (e == 0) costA[v] = best;
            costB[v][e] = best;
        }
    }
    printf("%lld\n", costA[1]);
    return 0;
}
