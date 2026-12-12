#include <bits/stdc++.h>
using namespace std;

static inline int rdint() {
    int c = getchar();
    while (c < '0' || c > '9') {
        if (c == EOF) return -1;
        c = getchar();
    }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return x;
}

int main() {
    int n = rdint();
    if (n < 0) return 0;
    int m = rdint(), q = rdint();

    vector<int> eu(max(m, 1)), ev(max(m, 1)), ew(max(m, 1));
    vector<int> head(n + 1, -1), nxt(2 * max(m, 1)), to(2 * max(m, 1)), wt(2 * max(m, 1));
    int ec = 0;
    for (int i = 0; i < m; i++) {
        int u = rdint(), v = rdint(), w = rdint();
        eu[i] = u; ev[i] = v; ew[i] = w;
        to[ec] = v; wt[ec] = w; nxt[ec] = head[u]; head[u] = ec++;
        to[ec] = u; wt[ec] = w; nxt[ec] = head[v]; head[v] = ec++;
    }

    // ---- iterative DFS: build DFS tree ----
    vector<int> dfn(n + 1, 0), par(n + 1, 0), pw(n + 1, 0), it(n + 1, 0);
    vector<char> isTree(max(m, 1), 0);
    vector<int> stk;
    stk.reserve(n + 1);
    int timer = 0;
    dfn[1] = ++timer; it[1] = head[1];
    stk.push_back(1);
    while (!stk.empty()) {
        int u = stk.back();
        int &e = it[u];
        while (e != -1 && dfn[to[e]] != 0) e = nxt[e];
        if (e == -1) { stk.pop_back(); continue; }
        isTree[e >> 1] = 1;
        int v = to[e], w = wt[e];
        dfn[v] = ++timer; par[v] = u; pw[v] = w; it[v] = head[v];
        stk.push_back(v);
        e = nxt[e];
    }

    // ---- block tree: round nodes 1..n, square nodes n+1..tot ----
    int tot = n;
    vector<int> pb(n + 1, 0);
    vector<long long> svt(n + 1, 0);
    vector<long long> wb(n + 1, 0);
    vector<long long> posV(n + 1, 0);
    vector<int> path;
    for (int i = 0; i < m; i++) {
        if (isTree[i]) continue;
        int x = eu[i], y = ev[i];
        if (dfn[x] < dfn[y]) swap(x, y);
        // y is the ancestor (top), x the tail
        path.clear();
        int v = x;
        while (v != y) { path.push_back(v); v = par[v]; }
        path.push_back(y);
        reverse(path.begin(), path.end());
        int k = (int)path.size();
        vector<long long> cw(k, 0);
        for (int j = 1; j < k; j++) cw[j] = cw[j - 1] + pw[path[j]];
        long long total = cw[k - 1] + (long long)ew[i];
        int S = ++tot;
        pb.push_back(y); wb.push_back(0); svt.push_back(total); posV.push_back(0);
        for (int j = 1; j < k; j++) {
            int u = path[j];
            pb[u] = S;
            posV[u] = cw[j];
            long long alt = total - cw[j];
            wb[u] = (cw[j] < alt ? cw[j] : alt);
        }
    }
    pb.resize(tot + 1, 0); wb.resize(tot + 1, 0); posV.resize(tot + 1, 0); svt.resize(tot + 1, 0);
    // bridge (tree) edges: parent stays the DFS-tree parent, edge weight is the road length
    for (int v = 2; v <= n; v++) {
        if (pb[v] == 0) { pb[v] = par[v]; wb[v] = pw[v]; }
    }

    // ---- children of block tree, then BFS for level & weighted depth ----
    vector<int> chHead(tot + 1, -1), chNxt(tot + 1, 0), chTo(tot + 1, 0);
    int cc = 0;
    for (int v = 2; v <= n; v++) { chTo[cc] = v; chNxt[cc] = chHead[pb[v]]; chHead[pb[v]] = cc++; }
    for (int v = n + 1; v <= tot; v++) { chTo[cc] = v; chNxt[cc] = chHead[pb[v]]; chHead[pb[v]] = cc++; }

    vector<int> lvl(tot + 1, 0);
    vector<long long> dep(tot + 1, 0);
    vector<int> bfs; bfs.reserve(tot);
    bfs.push_back(1);
    for (size_t qi = 0; qi < bfs.size(); qi++) {
        int u = bfs[qi];
        for (int e = chHead[u]; e != -1; e = chNxt[e]) {
            int v = chTo[e];
            lvl[v] = lvl[u] + 1;
            dep[v] = dep[u] + wb[v];
            bfs.push_back(v);
        }
    }

    // ---- binary lifting on block tree ----
    int LOG = 1;
    while ((1 << LOG) <= tot) LOG++;
    vector<vector<int> > up(LOG, vector<int>(tot + 1, 1));
    for (int v = 2; v <= tot; v++) up[0][v] = pb[v];
    up[0][1] = 1;
    for (int k = 1; k < LOG; k++)
        for (int v = 1; v <= tot; v++) up[k][v] = up[k - 1][up[k - 1][v]];

    vector<char> outBuf;
    outBuf.reserve((size_t)q * 12 + 8);
    char tmp[24];

    for (int qi = 0; qi < q; qi++) {
        int u = rdint(), v = rdint();
        if (u < 0) break;
        long long ans = 0;
        if (u != v) {
            int a = u, b = v;
            if (lvl[a] < lvl[b]) swap(a, b);
            int d = lvl[a] - lvl[b];
            for (int k = 0; k < LOG; k++) if ((d >> k) & 1) a = up[k][a];
            int l;
            if (a == b) l = a;
            else {
                for (int k = LOG - 1; k >= 0; k--)
                    if (up[k][a] != up[k][b]) { a = up[k][a]; b = up[k][b]; }
                l = up[0][a];
            }
            if (l <= n) {
                ans = dep[u] + dep[v] - 2LL * dep[l];
            } else {
                int tgt = lvl[l] + 1;
                int cu = u, cv = v;
                int du = lvl[cu] - tgt;
                for (int k = 0; k < LOG; k++) if ((du >> k) & 1) cu = up[k][cu];
                int dv = lvl[cv] - tgt;
                for (int k = 0; k < LOG; k++) if ((dv >> k) & 1) cv = up[k][cv];
                long long dd = posV[cu] - posV[cv];
                if (dd < 0) dd = -dd;
                long long alt = svt[l] - dd;
                long long cyc = dd < alt ? dd : alt;
                ans = (dep[u] - dep[cu]) + (dep[v] - dep[cv]) + cyc;
            }
        }
        int len = 0;
        if (ans == 0) tmp[len++] = '0';
        while (ans > 0) { tmp[len++] = char('0' + (int)(ans % 10)); ans /= 10; }
        while (len > 0) outBuf.push_back(tmp[--len]);
        outBuf.push_back('\n');
    }
    fwrite(outBuf.data(), 1, outBuf.size(), stdout);
    return 0;
}
