#include <cstdio>
#include <vector>

using namespace std;

/* Replace every edge value by a vertex potential: edge (u,v) = d[u] xor d[v].
   An experiment is just d[s] xor d[t] = w, maintained by a DSU with xor
   weights. A contradiction means Impossible; if the query graph stays
   disconnected the potentials are only fixed up to a constant per
   component and several edge assignments survive (No); otherwise all
   edge values are determined and we report the minimum and maximum. */
static vector<int> par, xr, sz;

static int findRoot(int x, int &acc) {
    int cur = 0;
    int r = x;
    while (par[r] != r) { cur ^= xr[r]; r = par[r]; }
    /* path compression: a second pass rewrites xr as "xor to the root" */
    int node = x, carry = 0;
    while (par[node] != node) {
        int p = par[node], w = xr[node];
        par[node] = r;
        xr[node] = cur ^ carry;
        carry ^= w;
        node = p;
    }
    acc = cur;
    return r;
}

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int n, m;
        scanf("%d %d", &n, &m);
        vector<int> eu(n - 1), ev(n - 1);
        for (int i = 0; i < n - 1; ++i) {
            scanf("%d %d", &eu[i], &ev[i]);
            --eu[i]; --ev[i];
        }
        par.resize(n); xr.assign(n, 0); sz.assign(n, 1);
        for (int i = 0; i < n; ++i) par[i] = i;

        bool bad = false;
        for (int i = 0; i < m; ++i) {
            int s, t, w;
            scanf("%d %d %d", &s, &t, &w);
            --s; --t;
            if (bad) continue;
            int xs, xt;
            int rs = findRoot(s, xs);
            int rt = findRoot(t, xt);
            if (rs == rt) {
                if ((xs ^ xt) != w) bad = true;
            } else {
                if (sz[rs] > sz[rt]) { swap(rs, rt); swap(xs, xt); }
                par[rs] = rt;
                xr[rs] = xs ^ xt ^ w;
                sz[rt] += sz[rs];
            }
        }
        if (bad) { printf("Impossible\n"); continue; }

        int comps = 0;
        for (int i = 0; i < n; ++i) if (par[i] == i) ++comps;
        if (comps > 1) { printf("No\n"); continue; }

        int mn = 1 << 20, mx = -1;
        for (int i = 0; i < n - 1; ++i) {
            int a, b;
            findRoot(eu[i], a);
            findRoot(ev[i], b);
            int v = a ^ b;
            if (v < mn) mn = v;
            if (v > mx) mx = v;
        }
        printf("%d %d\n", mn, mx);
    }
    return 0;
}
