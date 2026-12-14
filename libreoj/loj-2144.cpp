#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int INF = 0x3f3f3f3f;
int x, n;
vector<vector<int>> g;
vector<int> cnt;
vector<array<int, 6>> f;

void dfs(int u, int fa) {
    cnt[u] = -1;
    for (int v : g[u]) {
        if (v != fa) {
            ++cnt[u];
            dfs(v, u);
        }
    }
}

inline void tension(int &a, int b) { if (b > a) a = b; }

void dp(int u, int fa) {
    for (int v : g[u]) if (v != fa) dp(v, u);
    for (int i = 0; i < 6; ++i) f[u][i] = -INF;

    // f[u][0]: one chain that can extend upward
    f[u][0] = cnt[u];
    for (int v : g[u]) if (v != fa)
        tension(f[u][0], f[v][0] + cnt[u]);

    // f[u][1]: one complete chain, not containing u
    for (int v : g[u]) if (v != fa) {
        tension(f[u][1], f[v][2] + 1);
        tension(f[u][1], f[v][1]);
    }

    // f[u][2]: one complete chain, containing u
    int mx1 = 0;
    f[u][2] = cnt[u] + 1;
    for (int v : g[u]) if (v != fa) {
        tension(f[u][2], mx1 + f[v][0] + cnt[u] + 1);
        tension(mx1, f[v][0]);
    }

    // f[u][3]: one complete chain plus one extendable chain
    for (int v : g[u]) if (v != fa)
        tension(f[u][3], f[v][3] + cnt[u]);

    int mx2 = 0;
    mx1 = -INF;
    for (int v : g[u]) if (v != fa) {
        tension(f[u][3], mx1 + f[v][0] + cnt[u]);
        tension(f[u][3], f[v][1] - 1 + mx2 + cnt[u]);
        tension(f[u][3], f[v][2] - 1 + mx2 + cnt[u]);
        tension(mx1, f[v][1] - 1);
        tension(mx1, f[v][2] - 1);
        tension(mx2, f[v][0]);
    }

    int mx3 = 0;
    mx1 = mx2 = 0;
    for (int v : g[u]) if (v != fa) {
        int v0 = f[v][0];
        if (v0 > mx1) swap(mx1, v0);
        if (v0 > mx2) swap(mx2, v0);
        if (v0 > mx3) swap(mx3, v0);
    }
    tension(f[u][3], mx1 + mx2 + cnt[u] + mx3);

    // f[u][4]: two complete chains, not containing u
    for (int v : g[u]) if (v != fa) {
        tension(f[u][4], f[v][5] + 1);
        tension(f[u][4], f[v][4]);
    }
    mx1 = -INF; mx2 = -INF;
    for (int v : g[u]) if (v != fa) {
        tension(f[u][4], f[v][1] + mx1 - 1);
        tension(f[u][4], f[v][1] + mx2);
        tension(f[u][4], f[v][2] + mx1);
        tension(f[u][4], f[v][2] + mx2 + 1);
        tension(mx1, f[v][1]);
        tension(mx2, f[v][2]);
    }

    // f[u][5]: two complete chains, containing u
    mx1 = -INF; mx2 = 0;
    for (int v : g[u]) if (v != fa) {
        tension(f[u][5], mx1 + f[v][0] + cnt[u] + 1);
        tension(f[u][5], f[v][3] + mx2 + cnt[u] + 1);
        tension(mx1, f[v][3]);
        tension(mx2, f[v][0]);
    }
    int mx4 = 0;
    mx1 = mx2 = mx3 = 0;
    for (int v : g[u]) if (v != fa) {
        int v0 = f[v][0];
        if (v0 > mx1) swap(mx1, v0);
        if (v0 > mx2) swap(mx2, v0);
        if (v0 > mx3) swap(mx3, v0);
        if (v0 > mx4) swap(mx4, v0);
    }
    tension(f[u][5], mx1 + mx2 + mx3 + mx4 + cnt[u] + 1);

    vector<int> vec;
    vec.push_back(-1);
    for (int v : g[u]) if (v != fa) vec.push_back(v);
    int sz = (int)vec.size();
    vector<int> pre(sz + 1, 0), prepre(sz + 1, 0), suf(sz + 1, 0), sufsuf(sz + 1, 0);
    for (int i = 1; i < sz; ++i) {
        prepre[i] = max(prepre[i - 1], f[vec[i]][0] + pre[i - 1]);
        pre[i] = max(pre[i - 1], f[vec[i]][0]);
    }
    for (int i = sz - 1; i >= 1; --i) {
        sufsuf[i] = max(sufsuf[i + 1], f[vec[i]][0] + suf[i + 1]);
        suf[i] = max(suf[i + 1], f[vec[i]][0]);
    }
    for (int i = 1; i < sz; ++i) {
        int mx = max(f[vec[i]][1], f[vec[i]][2]);
        tension(f[u][5], mx + prepre[i - 1] + cnt[u]);
        tension(f[u][5], mx + sufsuf[i + 1] + cnt[u]);
        tension(f[u][5], mx + pre[i - 1] + suf[i + 1] + cnt[u]);
    }
}

int main() {
    int T;
    scanf("%d %d", &T, &x);
    while (T--) {
        scanf("%d", &n);
        int p0 = 0, p1 = 0, h0 = 0, h1 = 0;
        if (x >= 1) scanf("%d %d", &p0, &p1);
        if (x == 2) scanf("%d %d", &h0, &h1);
        (void)p0; (void)p1; (void)h0; (void)h1;
        g.assign(n, {});
        cnt.assign(n, 0);
        f.assign(n, {});
        for (int i = 0; i < n - 1; ++i) {
            int u, v;
            scanf("%d %d", &u, &v);
            --u; --v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        if (n == 1) { printf("0\n"); continue; }
        dfs(0, -1);
        dp(0, -1);
        printf("%d\n", max(0, max(f[0][4], f[0][5])));
    }
    return 0;
}
// Time: O(n), Memory: O(n)
