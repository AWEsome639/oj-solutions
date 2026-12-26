#include <bits/stdc++.h>
using namespace std;

static const int BUFSIZE = 1 << 20;
static char ibuf[BUFSIZE];
static int ipos = 0, ilen = 0;

static int readInt() {
    if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return 0; }
    char c;
    do {
        c = ibuf[ipos++];
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return 0; }
    } while (c <= ' ');
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) break; }
        c = ibuf[ipos++];
    }
    return x;
}

struct Edge { int u, v, w; };
static bool cmpEdge(const Edge& a, const Edge& b) { return a.w < b.w; }

struct BIT {
    int n;
    vector<int> t;
    BIT(int n = 0) : n(n), t(n + 1, 0) {}
    void add(int i, int v) { for (; i <= n; i += i & -i) t[i] += v; }
    int sum(int i) const { int s = 0; for (; i > 0; i -= i & -i) s += t[i]; return s; }
};

int main() {
    int n = readInt(), m = readInt();
    if (n <= 0) return 0;
    vector<int> off(n + 2, 0), len(n + 1, 0), items;
    items.reserve(1000000);
    int maxA = 0;
    for (int i = 1; i <= n; i++) {
        int num = readInt();
        len[i] = num;
        off[i] = (int)items.size();
        for (int j = 0; j < num; j++) {
            int a = readInt();
            items.push_back(a);
            if (a > maxA) maxA = a;
        }
    }
    vector<Edge> edges(m);
    for (int i = 0; i < m; i++) {
        int u = readInt(), v = readInt(), w = readInt();
        edges[i].u = u; edges[i].v = v; edges[i].w = w;
    }
    int q = readInt(), tmod = readInt();
    sort(edges.begin(), edges.end(), cmpEdge);
    int maxNodes = 2 * n + 5;
    vector<int> lc(maxNodes, 0), rc(maxNodes, 0), val(maxNodes, 0), kparent(maxNodes, 0);
    vector<int> dsu(n + 1), compRoot(n + 1);
    for (int i = 1; i <= n; i++) { dsu[i] = i; compRoot[i] = i; }
    function<int(int)> findf = [&](int x) {
        while (dsu[x] != x) { dsu[x] = dsu[dsu[x]]; x = dsu[x]; }
        return x;
    };
    int tot = n;
    for (int i = 0; i < m; i++) {
        int u = edges[i].u, v = edges[i].v, w = edges[i].w;
        int ru = findf(u), rv = findf(v);
        if (ru == rv) continue;
        ++tot;
        val[tot] = w;
        lc[tot] = compRoot[ru];
        rc[tot] = compRoot[rv];
        kparent[lc[tot]] = tot;
        kparent[rc[tot]] = tot;
        if (dsu[ru] < dsu[rv]) { dsu[rv] = ru; compRoot[ru] = tot; }
        else { dsu[ru] = rv; compRoot[rv] = tot; }
        if (tot == 2 * n - 1) break;
    }
    int root = compRoot[findf(1)];
    // DFS leaf order
    vector<int> leafPos(n + 1, 0), invPos(n + 1, 0), L(maxNodes, 0), R(maxNodes, 0);
    vector<int> stk;
    stk.reserve(n);
    stk.push_back(root);
    int timer = 0;
    while (!stk.empty()) {
        int u = stk.back(); stk.pop_back();
        if (u <= n) {
            leafPos[u] = ++timer;
            invPos[timer] = u;
        } else {
            stk.push_back(rc[u]);
            stk.push_back(lc[u]);
        }
    }
    for (int u = 1; u <= n; u++) { L[u] = R[u] = leafPos[u]; }
    for (int u = n + 1; u <= tot; u++) {
        L[u] = min(L[lc[u]], L[rc[u]]);
        R[u] = max(R[lc[u]], R[rc[u]]);
    }
    // bucket nodes by R
    vector<int> bhead(n + 1, -1), bnext(tot + 1, -1);
    for (int u = 1; u <= tot; u++) {
        int r = R[u];
        bnext[u] = bhead[r];
        bhead[r] = u;
    }
    vector<int> distinctCnt(tot + 1, 0);
    vector<int> last(maxA + 1, 0);
    BIT bit(n);
    for (int p = 1; p <= n; p++) {
        int u = invPos[p];
        int start = off[u], endp = off[u] + len[u];
        for (int j = start; j < endp; j++) {
            int c = items[j];
            if (last[c]) bit.add(last[c], -1);
            bit.add(p, 1);
            last[c] = p;
        }
        for (int v = bhead[p]; v != -1; v = bnext[v]) {
            distinctCnt[v] = bit.sum(p) - bit.sum(L[v] - 1);
        }
    }
    // binary lifting on Kruskal tree
    int LOG = 1;
    while ((1 << LOG) <= tot) LOG++;
    vector<int> up((size_t)LOG * (tot + 1), 0);
    for (int u = 1; u <= tot; u++) up[u] = kparent[u];
    for (int k = 1; k < LOG; k++) {
        int* prev = &up[(size_t)(k - 1) * (tot + 1)];
        int* cur = &up[(size_t)k * (tot + 1)];
        for (int u = 1; u <= tot; u++) cur[u] = prev[prev[u]];
    }
    long long lastans = 0;
    string out; out.reserve((size_t)q * 4);
    char buf[32];
    for (int qi = 0; qi < q; qi++) {
        long long ps = readInt(), pt = readInt();
        int s = (int)((ps ^ lastans) % n) + 1;
        int t = (int)((pt ^ lastans) % tmod) + 1;
        long long ans;
        if (distinctCnt[s] >= t) {
            ans = 0;
        } else if (distinctCnt[root] < t) {
            ans = -1;
        } else {
            int cur = s;
            for (int k = LOG - 1; k >= 0; k--) {
                int a = up[(size_t)k * (tot + 1) + cur];
                if (a && distinctCnt[a] < t) cur = a;
            }
            int p = kparent[cur];
            ans = val[p];
        }
        lastans = (ans == -1 ? 0 : ans);
        int l = snprintf(buf, sizeof(buf), "%lld\n", ans);
        out.append(buf, l);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
