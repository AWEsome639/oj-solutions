#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll INF = (ll)4e18;

int N, M;
vector<vector<int>> g;
vector<ll> D;
vector<char> vis;

struct DP {
    vector<ll> s0, s1, s2;
    int sz;
};

DP dfs(int u, int p) {
    vis[u] = 1;
    DP cur;
    cur.s0.assign(2, INF);
    cur.s1.assign(2, INF);
    cur.s2.assign(2, INF);
    cur.s0[0] = 0;
    cur.s1[1] = D[u];
    cur.sz = 1;
    for (int v : g[u]) {
        if (v == p) continue;
        DP c = dfs(v, u);
        int nsz = cur.sz + c.sz;
        vector<ll> n0(nsz + 1, INF), n1(nsz + 1, INF), n2(nsz + 1, INF);
        for (int a = 0; a <= cur.sz; a++) {
            for (int b = 0; b <= c.sz; b++) {
                ll v0 = cur.s0[a], v1 = cur.s1[a], v2 = cur.s2[a];
                ll c0 = c.s0[b], c1 = c.s1[b], c2 = c.s2[b];
                if (v0 < INF) {
                    ll child = min(c0, c2);
                    if (child < INF) n0[a + b] = min(n0[a + b], v0 + child);
                }
                if (v1 < INF) {
                    if (c0 < INF) n1[a + b] = min(n1[a + b], v1 + c0);
                    ll childSel = min(c1, c2);
                    if (childSel < INF) n2[a + b] = min(n2[a + b], v1 + childSel);
                }
                if (v2 < INF) {
                    ll child2 = min(min(c0, c1), c2);
                    if (child2 < INF) n2[a + b] = min(n2[a + b], v2 + child2);
                }
            }
        }
        cur.s0 = n0; cur.s1 = n1; cur.s2 = n2; cur.sz = nsz;
    }
    return cur;
}

struct FastScanner {
    static const int BUFSIZE = 1 << 20;
    char buf[BUFSIZE];
    int idx = 0, size = 0;
    inline char getChar() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size == 0) return 0;
        }
        return buf[idx++];
    }
    template<class T>
    bool readInt(T &out) {
        char c;
        do { c = getChar(); if (!c) return false; } while (c <= ' ');
        bool neg = false;
        if (c == '-') { neg = true; c = getChar(); }
        T val = 0;
        while (c >= '0' && c <= '9') { val = val * 10 + (c - '0'); c = getChar(); }
        out = neg ? -val : val;
        return true;
    }
};

int main() {
    FastScanner fs;
    if (!fs.readInt(N)) return 0;
    fs.readInt(M);
    D.assign(N + 1, 0);
    g.assign(N + 1, {});
    for (int i = 1; i <= N; i++) fs.readInt(D[i]);
    for (int i = 0; i < M; i++) {
        int a, b; fs.readInt(a); fs.readInt(b);
        g[a].push_back(b); g[b].push_back(a);
    }
    // Forest may have several connected components: combine all of them,
    // not only the component containing vertex 1.
    vis.assign(N + 1, 0);
    vector<ll> global(1, 0);
    int gsz = 0;
    for (int r = 1; r <= N; r++) {
        if (vis[r]) continue;
        DP root = dfs(r, 0);
        vector<ll> comp(root.sz + 1, INF);
        for (int k = 0; k <= root.sz; k++) {
            comp[k] = min(root.s0[k], root.s2[k]);
        }
        vector<ll> ng(gsz + root.sz + 1, INF);
        for (int a = 0; a <= gsz; a++) {
            if (global[a] >= INF) continue;
            for (int b = 0; b <= root.sz; b++) {
                if (comp[b] >= INF) continue;
                ng[a + b] = min(ng[a + b], global[a] + comp[b]);
            }
        }
        global.swap(ng);
        gsz += root.sz;
    }
    vector<ll> best(N + 1, INF);
    for (int k = 0; k <= gsz; k++) best[k] = global[k];
    // answer(S) = max k such that some feasible count k' >= k has cost <= S
    // => suffix minima makes the predicate monotone.
    for (int k = N - 1; k >= 0; k--) best[k] = min(best[k], best[k + 1]);
    int Q; fs.readInt(Q);
    string out;
    out.reserve((size_t)Q * 5);
    while (Q--) {
        ll S; fs.readInt(S);
        int lo = 0, hi = N;
        while (lo < hi) {
            int mid = (lo + hi + 1) / 2;
            if (best[mid] <= S) lo = mid; else hi = mid - 1;
        }
        out += to_string(lo);
        out += '\n';
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
// Time: O(N^2 + Q log N), Memory: O(N^2)
