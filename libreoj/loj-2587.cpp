#include <bits/stdc++.h>
using namespace std;

/* Duathlon.
   A city c can be the middle point of a simple s-c-f walk iff c belongs to a
   block (biconnected component / a single road) that lies on the round-square
   tree path between s and f.  So for every c we count the ordered pairs that
   are *not* separated by such a block: those are pairs living inside one branch
   hanging from a block incident with c.  Each branch contributes m*(m-1) where
   m is its number of cities. */

static const int MAXV = 400005;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<int> eu(m), ev(m);
    vector<int> ghead(n + 1, -1), gnxt, gto;
    gnxt.reserve(2 * m); gto.reserve(2 * m);
    for (int i = 0; i < m; ++i) {
        int u, v;
        scanf("%d %d", &u, &v);
        eu[i] = u; ev[i] = v;
        gnxt.push_back(ghead[u]); gto.push_back(v); ghead[u] = (int)gnxt.size() - 1;
        gnxt.push_back(ghead[v]); gto.push_back(u); ghead[v] = (int)gnxt.size() - 1;
    }
    /* ---------- biconnected components ---------- */
    vector<int> dfn(n + 1, 0), low(n + 1, 0), it(n + 1, -1), parEdge(n + 1, -1);
    vector<int> estack, frame;
    vector<vector<int> > blocks;
    int timer = 0;
    for (int r = 1; r <= n; ++r) {
        if (dfn[r]) continue;
        dfn[r] = low[r] = ++timer;
        it[r] = ghead[r];
        parEdge[r] = -1;
        frame.push_back(r);
        while (!frame.empty()) {
            int u = frame.back();
            if (it[u] != -1) {
                int e = it[u];
                it[u] = gnxt[e];
                int v = gto[e];
                if (parEdge[u] != -1 && e == (parEdge[u] ^ 1)) continue;
                if (!dfn[v]) {
                    estack.push_back(e >> 1);
                    dfn[v] = low[v] = ++timer;
                    it[v] = ghead[v];
                    parEdge[v] = e;
                    frame.push_back(v);
                } else if (dfn[v] < dfn[u]) {
                    estack.push_back(e >> 1);
                    if (dfn[v] < low[u]) low[u] = dfn[v];
                }
            } else {
                frame.pop_back();
                if (!frame.empty()) {
                    int p = frame.back();
                    if (low[u] < low[p]) low[p] = low[u];
                    if (low[u] >= dfn[p]) {
                        vector<int> vs;
                        while (true) {
                            int e = estack.back();
                            estack.pop_back();
                            vs.push_back(eu[e]);
                            vs.push_back(ev[e]);
                            if (e == (parEdge[u] >> 1)) break;
                        }
                        sort(vs.begin(), vs.end());
                        vs.erase(unique(vs.begin(), vs.end()), vs.end());
                        blocks.push_back(vs);
                    }
                } else {
                    estack.clear();
                }
            }
        }
    }
    /* ---------- block cut tree ---------- */
    int B = (int)blocks.size();
    int tot = n + B + 1;
    vector<int> bh(tot, -1), bn, bt;
    bn.reserve(4 * (size_t)(n + m) + 10);
    for (int b = 0; b < B; ++b) {
        int sq = n + 1 + b;
        for (size_t t = 0; t < blocks[b].size(); ++t) {
            int v = blocks[b][t];
            bn.push_back(bh[sq]); bt.push_back(v); bh[sq] = (int)bn.size() - 1;
            bn.push_back(bh[v]); bt.push_back(sq); bh[v] = (int)bn.size() - 1;
        }
    }
    /* ---------- process every component of the block cut tree ---------- */
    vector<int> par(tot, 0), sz(tot, 0);
    vector<long long> bad(tot, 0);
    vector<char> vis(tot, 0);
    vector<int> order;
    unsigned long long answer = 0;
    for (int r = 1; r <= n; ++r) {
        if (vis[r]) continue;
        order.clear();
        order.push_back(r);
        vis[r] = 1;
        par[r] = 0;
        long long compSize = 0;
        for (size_t i = 0; i < order.size(); ++i) {
            int u = order[i];
            if (u <= n) ++compSize;
            for (int e = bh[u]; e != -1; e = bn[e]) {
                int v = bt[e];
                if (vis[v]) continue;
                vis[v] = 1;
                par[v] = u;
                order.push_back(v);
            }
        }
        for (int i = (int)order.size() - 1; i >= 0; --i) {
            int u = order[i];
            if (u <= n) {
                sz[u] = 1;
                for (int e = bh[u]; e != -1; e = bn[e]) {
                    int v = bt[e];
                    if (par[v] == u) sz[u] += sz[v];
                }
            } else {
                sz[u] = 0;
                for (int e = bh[u]; e != -1; e = bn[e]) {
                    int v = bt[e];
                    if (par[v] == u) sz[u] += sz[v];
                }
            }
        }
        for (int i = (int)order.size() - 1; i >= 0; --i) {
            int u = order[i];
            if (u <= n) continue;   /* square node */
            int p = par[u];
            long long T = 0;
            for (int e = bh[u]; e != -1; e = bn[e]) {
                int v = bt[e];
                if (par[v] == u) T += (long long)sz[v] * (sz[v] - 1);
            }
            if (p) bad[p] += T;
            long long outer = compSize - sz[u];
            long long base = outer * (outer - 1);
            for (int e = bh[u]; e != -1; e = bn[e]) {
                int v = bt[e];
                if (par[v] != u) continue;
                bad[v] += base + T - (long long)sz[v] * (sz[v] - 1);
            }
        }
        long long allPairs = (compSize - 1) * (compSize - 2);
        for (size_t i = 0; i < order.size(); ++i) {
            int u = order[i];
            if (u > n) continue;
            answer += (unsigned long long)(allPairs - bad[u]);
        }
    }
    printf("%llu\n", answer);
    return 0;
}
