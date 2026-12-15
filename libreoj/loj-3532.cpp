#include <bits/stdc++.h>
#include <cstdio>
using namespace std;

static char ibuf[1 << 20];
static size_t ipos = 0, ilen = 0;
static inline int readInt() {
    char c;
    do {
        if (ipos >= ilen) { ilen = fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (!ilen) return 0; }
        c = ibuf[ipos++];
    } while (c <= ' ');
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (ipos >= ilen) { ilen = fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (!ilen) return x; }
        c = ibuf[ipos++];
    }
    return x;
}

static char obuf[1 << 20];
static size_t opos = 0;
static inline void flushOut() { fwrite(obuf, 1, opos, stdout); opos = 0; }
static inline void putChar(char c) {
    if (opos == sizeof(obuf)) flushOut();
    obuf[opos++] = c;
}
static inline void writeInt(int x) {
    char tmp[16]; int t = 0;
    if (x == 0) { putChar('0'); return; }
    while (x > 0) { tmp[t++] = char('0' + x % 10); x /= 10; }
    while (t > 0) putChar(tmp[--t]);
}

struct Desc { int lc, rc, cnt, len; };
static inline Desc concatD(const Desc& a, const Desc& b) {
    if (a.len == 0) return b;
    if (b.len == 0) return a;
    Desc r;
    r.lc = a.lc; r.rc = b.rc; r.len = a.len + b.len;
    r.cnt = a.cnt + b.cnt + (a.rc == b.lc ? 1 : 0);
    return r;
}

int S, LG;
vector<int> slc, src, scnt, slazy, slen;

inline void pull(int k) {
    int l = k << 1, r = l | 1;
    if (slen[l] == 0) {
        slc[k] = slc[r]; src[k] = src[r]; scnt[k] = scnt[r];
    } else if (slen[r] == 0) {
        slc[k] = slc[l]; src[k] = src[l]; scnt[k] = scnt[l];
    } else {
        slc[k] = slc[l]; src[k] = src[r];
        scnt[k] = scnt[l] + scnt[r] + (src[l] == slc[r] ? 1 : 0);
    }
}
inline void applyNode(int k, int c) {
    slc[k] = src[k] = c;
    scnt[k] = slen[k] > 0 ? slen[k] - 1 : 0;
    if (k < S) slazy[k] = c;
}
inline void pushDown(int k) {
    int c = slazy[k];
    if (c >= 0) {
        applyNode(k << 1, c);
        applyNode(k << 1 | 1, c);
        slazy[k] = -1;
    }
}
inline void rangeAssign(int l, int r, int c) {
    l += S; r += S;
    int l0 = l, r0 = r;
    for (int i = LG; i > 0; --i) {
        if (((l0 >> i) << i) != l0) pushDown(l0 >> i);
        if (((r0 >> i) << i) != r0) pushDown((r0 - 1) >> i);
    }
    while (l < r) {
        if (l & 1) applyNode(l++, c);
        if (r & 1) applyNode(--r, c);
        l >>= 1; r >>= 1;
    }
    for (int i = 1; i <= LG; ++i) {
        if (((l0 >> i) << i) != l0) pull(l0 >> i);
        if (((r0 >> i) << i) != r0) pull((r0 - 1) >> i);
    }
}
inline Desc rangeQuery(int l, int r) {
    l += S; r += S;
    int l0 = l, r0 = r;
    for (int i = LG; i > 0; --i) {
        if (((l0 >> i) << i) != l0) pushDown(l0 >> i);
        if (((r0 >> i) << i) != r0) pushDown((r0 - 1) >> i);
    }
    Desc left = {-1, -1, 0, 0}, right = {-1, -1, 0, 0};
    while (l < r) {
        if (l & 1) {
            Desc d = {slc[l], src[l], scnt[l], slen[l]};
            left = concatD(left, d);
            ++l;
        }
        if (r & 1) {
            --r;
            Desc d = {slc[r], src[r], scnt[r], slen[r]};
            right = concatD(d, right);
        }
        l >>= 1; r >>= 1;
    }
    return concatD(left, right);
}
static inline Desc revD(Desc a) { swap(a.lc, a.rc); return a; }

int main() {
    if (!freopen("edge.in", "r", stdin)) return 0;
    if (!freopen("edge.out", "w", stdout)) return 0;
    LG = 1;
    while ((1 << LG) < 200000) ++LG;
    // S will be computed per test; LG is log2(S).
    int T = readInt();
    while (T--) {
        int n = readInt(), m = readInt();
        if (n <= 0) continue;

        vector<int> head(n + 1, -1), to(2 * n + 2), nxt(2 * n + 2);
        int ec = 0;
        auto addEdge = [&](int u, int v) {
            to[ec] = v; nxt[ec] = head[u]; head[u] = ec++;
        };
        for (int i = 1; i < n; ++i) {
            int u = readInt(), v = readInt();
            addEdge(u, v); addEdge(v, u);
        }

        vector<int> par(n + 1, 0), dep(n + 1, 0), sz(n + 1, 0), heavy(n + 1, 0), top(n + 1, 0), pos(n + 1, 0);
        vector<int> order;
        order.reserve(n);
        order.push_back(1);
        for (size_t i = 0; i < order.size(); ++i) {
            int u = order[i];
            for (int e = head[u]; e != -1; e = nxt[e]) {
                int v = to[e];
                if (v == par[u]) continue;
                par[v] = u;
                dep[v] = dep[u] + 1;
                order.push_back(v);
            }
        }
        for (int i = n - 1; i >= 0; --i) {
            int u = order[i];
            sz[u] = 1;
            int best = 0, hv = 0;
            for (int e = head[u]; e != -1; e = nxt[e]) {
                int v = to[e];
                if (par[v] != u) continue;
                sz[u] += sz[v];
                if (sz[v] > best) { best = sz[v]; hv = v; }
            }
            heavy[u] = hv;
        }
        vector<pair<int,int>> stk;
        stk.reserve(n);
        stk.push_back(make_pair(1, 1));
        int cur = 0;
        while (!stk.empty()) {
            int start = stk.back().first, h = stk.back().second;
            stk.pop_back();
            for (int u = start; u != 0; u = heavy[u]) {
                top[u] = h;
                pos[u] = cur++;
                for (int e = head[u]; e != -1; e = nxt[e]) {
                    int v = to[e];
                    if (par[v] == u && v != heavy[u]) stk.push_back(make_pair(v, v));
                }
            }
        }

        S = 1; int lg = 0;
        while (S < n) { S <<= 1; ++lg; }
        LG = lg;
        slc.assign(2 * S, -1); src.assign(2 * S, -1); scnt.assign(2 * S, 0);
        slen.assign(2 * S, 0); slazy.assign(S, -1);
        for (int i = 0; i < n; ++i) {
            int k = S + i;
            slen[k] = 1;
            int c = i + 1;
            slc[k] = src[k] = c;
        }
        for (int k = S - 1; k >= 1; --k) {
            int l = k << 1, r = l | 1;
            slen[k] = slen[l] + slen[r];
            pull(k);
        }

        int color = n;
        while (m--) {
            int op = readInt(), a = readInt(), b = readInt();
            if (op == 1) {
                ++color;
                while (top[a] != top[b]) {
                    if (dep[top[a]] < dep[top[b]]) swap(a, b);
                    rangeAssign(pos[top[a]], pos[a] + 1, color);
                    a = par[top[a]];
                }
                if (dep[a] > dep[b]) swap(a, b);
                rangeAssign(pos[a], pos[b] + 1, color);
            } else {
                Desc L = {-1, -1, 0, 0}, R = {-1, -1, 0, 0};
                while (top[a] != top[b]) {
                    if (dep[top[a]] < dep[top[b]]) { swap(a, b); swap(L, R); }
                    Desc d = rangeQuery(pos[top[a]], pos[a] + 1);
                    L = concatD(d, L);
                    a = par[top[a]];
                }
                if (dep[a] > dep[b]) { swap(a, b); swap(L, R); }
                Desc mid = rangeQuery(pos[a], pos[b] + 1);
                Desc res = concatD(concatD(revD(L), mid), R);
                writeInt(res.cnt);
                putChar('\n');
            }
        }
    }
    flushOut();
    return 0;
}
