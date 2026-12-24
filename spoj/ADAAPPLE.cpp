#include <bits/stdc++.h>
using namespace std;
static const int BUFSIZE = 1 << 20;
static char fbuf[BUFSIZE];
static int fidx = 0, fsize = 0;
static inline char readChar() {
    if (fidx >= fsize) {
        fsize = (int)fread(fbuf, 1, BUFSIZE, stdin);
        fidx = 0;
        if (fsize <= 0) return 0;
    }
    return fbuf[fidx++];
}
static inline int nextInt() {
    char c;
    do { c = readChar(); if (!c) return -1; } while (c <= ' ');
    int x = 0;
    while (c > ' ') { x = x * 10 + (c - '0'); c = readChar(); }
    return x;
}
static string nextToken() {
    char c;
    do { c = readChar(); if (!c) return ""; } while (c <= ' ');
    string s;
    while (c > ' ') { s.push_back(c); c = readChar(); }
    return s;
}
int main() {
    int N = nextInt(), Q = nextInt();
    if (N < 0 || Q < 0) return 0;
    string s = nextToken();
    while ((int)s.size() < N) s += nextToken();
    vector<int> head(N, -1), to(2 * max(1, N - 1)), nxt(2 * max(1, N - 1));
    int ec = 0;
    auto addEdge = [&](int u, int v) { to[ec] = v; nxt[ec] = head[u]; head[u] = ec++; };
    for (int i = 0; i < N - 1; ++i) {
        int u = nextInt(), v = nextInt();
        addEdge(u, v); addEdge(v, u);
    }
    vector<int> par(N, -1), depth(N, 0), order;
    order.reserve(N);
    order.push_back(0);
    for (size_t i = 0; i < order.size(); ++i) {
        int v = order[i];
        for (int e = head[v]; e != -1; e = nxt[e]) {
            int u = to[e];
            if (u == par[v]) continue;
            par[u] = v; depth[u] = depth[v] + 1; order.push_back(u);
        }
    }
    vector<int> sz(N, 1), heavy(N, -1);
    for (int i = N - 1; i > 0; --i) {
        int v = order[i], p = par[v];
        sz[p] += sz[v];
        if (heavy[p] == -1 || sz[v] > sz[heavy[p]]) heavy[p] = v;
    }
    vector<int> hhead(N), pos(N);
    int timer = 0;
    vector<int> stk;
    stk.push_back(0);
    while (!stk.empty()) {
        int h = stk.back(); stk.pop_back();
        for (int v = h; v != -1; v = heavy[v]) {
            hhead[v] = h; pos[v] = timer++;
            for (int e = head[v]; e != -1; e = nxt[e]) {
                int u = to[e];
                if (u == par[v] || u == heavy[v]) continue;
                stk.push_back(u);
            }
        }
    }
    vector<int> bit(N + 1, 0);
    for (int i = 0; i < N; ++i) if (s[i] == '1') bit[pos[i] + 1]++;
    for (int i = 1; i <= N; ++i) {
        int j = i + (i & -i);
        if (j <= N) bit[j] += bit[i];
    }
    auto addBIT = [&](int p0, int delta) {
        for (int i = p0 + 1; i <= N; i += i & -i) bit[i] += delta;
    };
    auto prefBIT = [&](int k) { // sum of positions [0,k)
        int ssum = 0;
        for (int i = k; i > 0; i -= i & -i) ssum += bit[i];
        return ssum;
    };
    auto rangeSum = [&](int l, int r) { return prefBIT(r + 1) - prefBIT(l); };
    string out;
    out.reserve((size_t)Q * 4);
    for (int qi = 0; qi < Q; ++qi) {
        int type = nextInt();
        if (type == 0) {
            int idx = nextInt();
            if (s[idx] == '1') { s[idx] = '0'; addBIT(pos[idx], -1); }
            else { s[idx] = '1'; addBIT(pos[idx], +1); }
        } else {
            int u = nextInt(), v = nextInt();
            long long ones = 0, len = 0;
            int a = u, b = v;
            while (hhead[a] != hhead[b]) {
                if (depth[hhead[a]] < depth[hhead[b]]) swap(a, b);
                int ha = hhead[a];
                ones += rangeSum(pos[ha], pos[a]);
                len += pos[a] - pos[ha] + 1;
                a = par[ha];
            }
            if (depth[a] > depth[b]) swap(a, b);
            ones += rangeSum(pos[a], pos[b]);
            len += pos[b] - pos[a] + 1;
            if (ones == 0 || ones == len) out += "YES\n";
            else out += "NO\n";
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
