#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<int> head(n + 1, -1);
    vector<int> to(2 * m), nxt(2 * m);
    int ec = 0;
    for (int i = 0; i < m; ++i) {
        int u, v;
        scanf("%d %d", &u, &v);
        to[ec] = v; nxt[ec] = head[u]; head[u] = ec++;
        to[ec] = u; nxt[ec] = head[v]; head[v] = ec++;
    }
    vector<int> dfn(n + 1, 0), low(n + 1, 0), sz(n + 1, 0), par(n + 1, 0), it(n + 1, 0);
    int timer = 0;
    vector<int> st;
    st.reserve(n);
    for (int s = 1; s <= n; ++s) {
        if (dfn[s]) continue;
        dfn[s] = low[s] = ++timer;
        sz[s] = 1;
        par[s] = 0;
        it[s] = head[s];
        st.push_back(s);
        while (!st.empty()) {
            int u = st.back();
            int e = it[u];
            if (e != -1) {
                it[u] = nxt[e];
                int v = to[e];
                if (v == par[u]) continue;
                if (!dfn[v]) {
                    par[v] = u;
                    dfn[v] = low[v] = ++timer;
                    sz[v] = 1;
                    it[v] = head[v];
                    st.push_back(v);
                } else {
                    if (dfn[v] < low[u]) low[u] = dfn[v];
                }
            } else {
                st.pop_back();
                if (par[u]) {
                    int p = par[u];
                    if (low[u] < low[p]) low[p] = low[u];
                    sz[p] += sz[u];
                }
            }
        }
    }
    vector<long long> sumSz(n + 1, 0), sumSq(n + 1, 0);
    for (int v = 1; v <= n; ++v) {
        if (par[v]) {
            int p = par[v];
            if (low[v] >= dfn[p]) {
                long long s = sz[v];
                sumSz[p] += s;
                sumSq[p] += s * s;
            }
        }
    }
    for (int u = 1; u <= n; ++u) {
        long long rem = (long long)n - 1 - sumSz[u];
        long long sq = sumSq[u] + rem * rem;
        long long ans = 2LL * (n - 1) + 1LL * (n - 1) * (n - 1) - sq;
        printf("%lld\n", ans);
    }
    return 0;
}
