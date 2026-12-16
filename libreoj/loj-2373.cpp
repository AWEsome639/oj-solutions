#include <bits/stdc++.h>
using namespace std;

struct FastIO {
    static const int SZ = 1 << 20;
    char buf[SZ];
    int pos, len;
    FastIO() : pos(0), len(0) {}
    inline int gc() {
        if (pos >= len) {
            len = (int)fread(buf, 1, SZ, stdin);
            pos = 0;
            if (len <= 0) return -1;
        }
        return buf[pos++];
    }
    template <class T>
    bool readInt(T &out) {
        int c;
        do { c = gc(); if (c == -1) return false; } while (c <= ' ');
        T val = 0;
        while (c > ' ') { val = val * 10 + (c - '0'); c = gc(); }
        out = val;
        return true;
    }
};

struct Edge { int u, v, w; };

int main() {
    FastIO io;
    int N, M;
    if (!io.readInt(N)) return 0;
    io.readInt(M);
    vector<int> H(N + 1);
    for (int i = 1; i <= N; i++) io.readInt(H[i]);

    vector<int> head(N + 1, -1);
    vector<int> to(2 * M), nxt(2 * M);
    vector<Edge> edges(M);
    int ec = 0;
    for (int i = 0; i < M; i++) {
        int u, v, w;
        io.readInt(u); io.readInt(v); io.readInt(w);
        edges[i].u = u; edges[i].v = v; edges[i].w = w;
        to[ec] = v; nxt[ec] = head[u]; head[u] = ec++;
        to[ec] = u; nxt[ec] = head[v]; head[v] = ec++;
    }

    // Reachability from 1: can go u -> v iff H[u] >= H[v]
    vector<char> reach(N + 1, 0);
    vector<int> stk;
    stk.reserve(N);
    stk.push_back(1);
    reach[1] = 1;
    int cnt = 1;
    while (!stk.empty()) {
        int u = stk.back(); stk.pop_back();
        int hu = H[u];
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (!reach[v] && hu >= H[v]) {
                reach[v] = 1;
                cnt++;
                stk.push_back(v);
            }
        }
    }

    // Keep only edges with both endpoints reachable.
    // Orient every edge from higher to lower; for equal heights either way works.
    // Greedy (Kruskal) order: target (lower endpoint) height DESC, then weight ASC.
    int k = 0;
    for (int i = 0; i < M; i++) {
        int u = edges[i].u, v = edges[i].v;
        if (!reach[u] || !reach[v]) continue;
        edges[k++] = edges[i];
    }
    vector<int> h = H;
    sort(edges.begin(), edges.begin() + k, [&h](const Edge &a, const Edge &b) {
        int ha = a.u == 0 ? 0 : h[a.u];
        int hb = b.u == 0 ? 0 : h[b.u];
        int ma = min(ha, h[a.v]);
        int mb = min(hb, h[b.v]);
        if (ma != mb) return ma > mb;
        return a.w < b.w;
    });

    vector<int> par(N + 1), rnk(N + 1, 0);
    for (int i = 0; i <= N; i++) par[i] = i;
    // iterative find with path halving
    auto find = [&](int x) {
        while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
        return x;
    };
    long long total = 0;
    for (int i = 0; i < k; i++) {
        int a = find(edges[i].u), b = find(edges[i].v);
        if (a == b) continue;
        if (rnk[a] < rnk[b]) swap(a, b);
        par[b] = a;
        if (rnk[a] == rnk[b]) rnk[a]++;
        total += edges[i].w;
    }
    printf("%d %lld\n", cnt, total);
    return 0;
}
