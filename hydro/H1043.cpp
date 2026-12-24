#include <bits/stdc++.h>
using namespace std;
static const int BS = 1 << 20;
static char ibuf[BS];
static int ipos = 0, ilen = 0;
inline int gc() {
    if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BS, stdin); ipos = 0; if (ilen <= 0) return EOF; }
    return ibuf[ipos++];
}
inline int readInt() {
    int c = gc();
    while (c < '0' || c > '9') { if (c == EOF) return 0; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
struct Edge { int u, v, w; };
int main() {
    int n = readInt(), m = readInt(), q = readInt();
    vector<Edge> edges(m);
    for (int i = 0; i < m; ++i) {
        edges[i].u = readInt(); edges[i].v = readInt(); edges[i].w = readInt();
    }
    sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b) { return a.w < b.w; });
    int maxNodes = 2 * n + 5;
    vector<int> dsu(n + 1), rnode(n + 1), val(maxNodes, 0), lc(maxNodes, 0), rc(maxNodes, 0);
    for (int i = 1; i <= n; ++i) { dsu[i] = i; rnode[i] = i; }
    auto findr = [&](int x) {
        int r = x;
        while (dsu[r] != r) r = dsu[r];
        while (dsu[x] != r) { int y = dsu[x]; dsu[x] = r; x = y; }
        return r;
    };
    int tot = n;
    for (int i = 0; i < m && tot < 2 * n - 1; ++i) {
        int fu = findr(edges[i].u), fv = findr(edges[i].v);
        if (fu == fv) continue;
        ++tot;
        val[tot] = edges[i].w;
        lc[tot] = rnode[fu];
        rc[tot] = rnode[fv];
        dsu[fu] = fv;
        rnode[fv] = tot;
    }
    vector<Edge>().swap(edges);
    int E = 2 * tot - 1;
    vector<int> euler(E), dep(tot + 1, 0), first(tot + 1, -1), stk;
    stk.reserve(tot + 1);
    vector<unsigned char> state(tot + 1, 0);
    int ec = 0, root = tot;
    stk.push_back(root);
    while (!stk.empty()) {
        int u = stk.back();
        unsigned char s = state[u];
        if (s == 0) { if (first[u] < 0) first[u] = ec; euler[ec++] = u; state[u] = 1; }
        else if (s == 1) { state[u] = 2; int ch = lc[u]; if (ch) { dep[ch] = dep[u] + 1; stk.push_back(ch); } }
        else if (s == 2) { state[u] = 3; int ch = rc[u]; if (ch) { dep[ch] = dep[u] + 1; stk.push_back(ch); } }
        else { stk.pop_back(); if (!stk.empty()) euler[ec++] = stk.back(); }
    }
    vector<int> lg(E + 1, 0);
    for (int i = 2; i <= E; ++i) lg[i] = lg[i >> 1] + 1;
    int K = lg[E] + 1;
    vector<vector<int>> sp(K, vector<int>(E));
    sp[0].swap(euler);
    for (int k = 1; k < K; ++k) {
        int half = 1 << (k - 1), len = half << 1;
        const vector<int> &prev = sp[k - 1];
        vector<int> &cur = sp[k];
        for (int i = 0; i + len <= E; ++i) {
            int a = prev[i], b = prev[i + half];
            cur[i] = dep[a] < dep[b] ? a : b;
        }
    }
    long long ans = 0;
    for (int i = 1; i <= q; ++i) {
        int u = readInt(), v = readInt();
        int l = first[u], r = first[v];
        if (l > r) { int t = l; l = r; r = t; }
        int kk = lg[r - l + 1];
        const vector<int> &row = sp[kk];
        int a = row[l], b = row[r - (1 << kk) + 1];
        int w = dep[a] < dep[b] ? val[a] : val[b];
        ans ^= 1LL * w * i;
    }
    printf("%lld\n", ans);
    return 0;
}
