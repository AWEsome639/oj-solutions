#include <bits/stdc++.h>
using namespace std;
// CEOI 2015 Pipes: all bridges, O(N) memory (N<=1e5, M<=6e6, ML 16MB)
static const int MAXN = 100005;
int N, M;
static int head[MAXN], to[2 * MAXN], nxt[2 * MAXN], ec;
static int fa[MAXN], fb[MAXN];
static int eu[MAXN], ev[MAXN], xc;
static int parent_[MAXN], depth_[MAXN], sz[MAXN], heavy[MAXN], top_[MAXN], cnt[MAXN], order_[MAXN];
static char buf[1 << 20];
static int blen, bpos;
inline int readInt() {
    int x = 0;
    while (true) {
        if (bpos >= blen) { blen = (int)fread(buf, 1, sizeof(buf), stdin); bpos = 0; if (blen <= 0) return x; }
        char c = buf[bpos];
        if (c >= '0' && c <= '9') break;
        bpos++;
    }
    while (true) {
        if (bpos >= blen) { blen = (int)fread(buf, 1, sizeof(buf), stdin); bpos = 0; if (blen <= 0) return x; }
        char c = buf[bpos];
        if (c < '0' || c > '9') { bpos++; return x; }
        x = x * 10 + (c - '0'); bpos++;
    }
}
inline int find1(int x) { while (fa[x] != x) { fa[x] = fa[fa[x]]; x = fa[x]; } return x; }
inline int find2(int x) { while (fb[x] != x) { fb[x] = fb[fb[x]]; x = fb[x]; } return x; }
inline void addTree(int u, int v) {
    ++ec; to[ec] = v; nxt[ec] = head[u]; head[u] = ec;
    ++ec; to[ec] = u; nxt[ec] = head[v]; head[v] = ec;
}
int main() {
    N = readInt(); M = readInt();
    for (int i = 1; i <= N; ++i) { fa[i] = i; fb[i] = i; head[i] = 0; }
    for (int i = 0; i < M; ++i) {
        int u = readInt(), v = readInt();
        int a = find1(u), b = find1(v);
        if (a != b) {
            if (a < b) { fa[a] = b; } else { fa[b] = a; }
            addTree(u, v);
        } else {
            int c = find2(u), d = find2(v);
            if (c != d) {
                if (c < d) { fb[c] = d; } else { fb[d] = c; }
                ++xc; eu[xc] = u; ev[xc] = v;
            }
        }
    }
    int oc = 0;
    static int stk[MAXN];
    // iterative DFS over spanning forest: parent, depth, discovery order
    // reuse sz[] as visited marker during traversal, then recompute subtree sizes
    for (int i = 1; i <= N; ++i) sz[i] = 0;
    for (int root = 1; root <= N; ++root) {
        if (sz[root]) continue;
        sz[root] = 1; parent_[root] = 0; depth_[root] = 0;
        int sp = 0; stk[sp++] = root;
        while (sp > 0) {
            int u = stk[--sp];
            order_[oc++] = u;
            for (int e = head[u]; e; e = nxt[e]) {
                int v = to[e];
                if (v == parent_[u]) continue;
                if (sz[v]) continue;
                sz[v] = 1; parent_[v] = u; depth_[v] = depth_[u] + 1;
                stk[sp++] = v;
            }
        }
    }
    // subtree sizes / heavy child
    for (int i = 1; i <= N; ++i) { sz[i] = 1; heavy[i] = 0; }
    for (int i = N - 1; i >= 0; --i) {
        int u = order_[i];
        int p = parent_[u];
        if (p) {
            sz[p] += sz[u];
            if (heavy[p] == 0 || sz[u] > sz[heavy[p]]) heavy[p] = u;
        }
    }
    // heavy-light tops (order is parent-before-child)
    for (int i = 0; i < N; ++i) {
        int u = order_[i];
        int p = parent_[u];
        if (p == 0) top_[u] = u;
        else top_[u] = (heavy[p] == u) ? top_[p] : u;
    }
    auto lca = [&](int u, int v) {
        while (top_[u] != top_[v]) {
            if (depth_[top_[u]] > depth_[top_[v]]) u = parent_[top_[u]];
            else v = parent_[top_[v]];
        }
        return depth_[u] < depth_[v] ? u : v;
    };
    for (int i = 1; i <= xc; ++i) {
        int u = eu[i], v = ev[i];
        int w = lca(u, v);
        cnt[u]++; cnt[v]++; cnt[w] -= 2;
    }
    // accumulate subtree diffs in reverse discovery order; cnt[u]==0 => bridge (parent[u],u)
    for (int i = N - 1; i >= 0; --i) {
        int u = order_[i];
        int p = parent_[u];
        if (p) {
            if (cnt[u] == 0) printf("%d %d\n", p, u);
            cnt[p] += cnt[u];
        }
    }
    return 0;
}
