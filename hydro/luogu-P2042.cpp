// Sequence maintenance with an implicit treap (FHQ treap) and lazy tags.
// Supports: insert / delete / range assign / range reverse / range sum / global max subarray sum.
#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 800005;
static const int NEG = -1000000000;
static const int NOCOV = 2000000000;

static int p_l[MAXN], p_r[MAXN], p_v[MAXN], p_sz[MAXN], p_sum[MAXN];
static int p_pre[MAXN], p_suf[MAXN], p_best[MAXN], p_cov[MAXN];
static unsigned int p_pri[MAXN];
static unsigned char p_rev[MAXN];

static int freeList[MAXN];
static int freeTop = 0;
static int poolCnt = 0;
static int tstack[MAXN];
static unsigned int rngState = 2463534242u;

namespace io {
    const int IBUF = 1 << 16;
    char buf[IBUF];
    int blen = 0, bpos = 0;
    inline char gc() {
        if (bpos >= blen) {
            blen = (int)fread(buf, 1, IBUF, stdin);
            bpos = 0;
            if (blen <= 0) return 0;
        }
        return buf[bpos++];
    }
    inline bool readInt(int &out) {
        char c;
        do { c = gc(); if (!c) return false; } while (c != '-' && (c < '0' || c > '9'));
        int sign = 1;
        if (c == '-') { sign = -1; c = gc(); }
        int x = 0;
        while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
        out = x * sign;
        return true;
    }
    inline bool readWord(char *s) {
        char c;
        do { c = gc(); if (!c) return false; } while (c <= ' ');
        int n = 0;
        while (c > ' ') { s[n++] = c; c = gc(); if (!c) break; }
        s[n] = 0;
        return true;
    }
}

static inline unsigned int nextRand() {
    rngState ^= rngState << 13;
    rngState ^= rngState >> 17;
    rngState ^= rngState << 5;
    return rngState;
}

static inline int newNode(int v) {
    int x;
    if (freeTop) x = freeList[--freeTop];
    else x = ++poolCnt;
    p_l[x] = 0; p_r[x] = 0; p_v[x] = v;
    p_sz[x] = 1; p_sum[x] = v;
    p_pre[x] = v; p_suf[x] = v; p_best[x] = v;
    p_cov[x] = NOCOV; p_rev[x] = 0;
    p_pri[x] = nextRand();
    return x;
}

static inline void pushUp(int x) {
    int l = p_l[x], r = p_r[x];
    p_sz[x] = p_sz[l] + p_sz[r] + 1;
    p_sum[x] = p_sum[l] + p_sum[r] + p_v[x];
    p_pre[x] = max(p_pre[l], p_sum[l] + p_v[x] + max(0, p_pre[r]));
    p_suf[x] = max(p_suf[r], p_sum[r] + p_v[x] + max(0, p_suf[l]));
    p_best[x] = max(max(p_best[l], p_best[r]),
                   p_v[x] + max(0, p_pre[r]) + max(0, p_suf[l]));
}

static inline void applyCover(int x, int c) {
    if (!x) return;
    p_v[x] = c;
    p_sum[x] = p_sz[x] * c;
    if (c >= 0) { p_pre[x] = p_suf[x] = p_best[x] = p_sum[x]; }
    else { p_pre[x] = p_suf[x] = p_best[x] = c; }
    p_cov[x] = c;
    p_rev[x] = 0;
}

static inline void applyRev(int x) {
    if (!x) return;
    int t = p_l[x]; p_l[x] = p_r[x]; p_r[x] = t;
    t = p_pre[x]; p_pre[x] = p_suf[x]; p_suf[x] = t;
    p_rev[x] ^= 1;
}

static inline void pushDown(int x) {
    if (p_cov[x] != NOCOV) {
        applyCover(p_l[x], p_cov[x]);
        applyCover(p_r[x], p_cov[x]);
        p_cov[x] = NOCOV;
    }
    if (p_rev[x]) {
        applyRev(p_l[x]);
        applyRev(p_r[x]);
        p_rev[x] = 0;
    }
}

// Split the treap into a (first k nodes) and b (the rest).
static void split(int x, int k, int &a, int &b) {
    if (!x) { a = 0; b = 0; return; }
    pushDown(x);
    if (p_sz[p_l[x]] >= k) {
        split(p_l[x], k, a, p_l[x]);
        b = x;
        pushUp(b);
    } else {
        split(p_r[x], k - p_sz[p_l[x]] - 1, p_r[x], b);
        a = x;
        pushUp(a);
    }
}

static int mergeTree(int a, int b) {
    if (!a) return b;
    if (!b) return a;
    if (p_pri[a] > p_pri[b]) {
        pushDown(a);
        p_r[a] = mergeTree(p_r[a], b);
        pushUp(a);
        return a;
    } else {
        pushDown(b);
        p_l[b] = mergeTree(a, p_l[b]);
        pushUp(b);
        return b;
    }
}

static void pushUpAll(int x) {
    if (!x) return;
    pushUpAll(p_l[x]);
    pushUpAll(p_r[x]);
    pushUp(x);
}

// Build a treap from n values read from the input in O(n) with a Cartesian tree.
static int buildFromReader(int n) {
    int top = 0;
    for (int i = 0; i < n; i++) {
        int v = 0;
        io::readInt(v);
        int cur = newNode(v);
        int last = 0;
        while (top > 0 && p_pri[tstack[top - 1]] < p_pri[cur]) last = tstack[--top];
        p_l[cur] = last;
        if (top > 0) p_r[tstack[top - 1]] = cur;
        tstack[top++] = cur;
    }
    if (!top) return 0;
    int root = tstack[0];
    pushUpAll(root);
    return root;
}

static void recycle(int x) {
    int top = 0;
    tstack[top++] = x;
    while (top) {
        int y = tstack[--top];
        if (!y) continue;
        freeList[freeTop++] = y;
        if (p_l[y]) tstack[top++] = p_l[y];
        if (p_r[y]) tstack[top++] = p_r[y];
    }
}

int main() {
    p_sz[0] = 0; p_sum[0] = 0;
    p_pre[0] = p_suf[0] = p_best[0] = NEG;
    p_l[0] = p_r[0] = 0; p_cov[0] = NOCOV; p_rev[0] = 0; p_pri[0] = 0;

    int n, m;
    if (!io::readInt(n)) return 0;
    io::readInt(m);
    int root = buildFromReader(n);

    char cmd[32];
    for (int q = 0; q < m; q++) {
        if (!io::readWord(cmd)) break;
        if (cmd[0] == 'I') {
            int pos, tot;
            io::readInt(pos); io::readInt(tot);
            int a, b;
            split(root, pos, a, b);
            int t = buildFromReader(tot);
            root = mergeTree(mergeTree(a, t), b);
        } else if (cmd[0] == 'D') {
            int pos, tot;
            io::readInt(pos); io::readInt(tot);
            int a, b, mid;
            split(root, pos - 1, a, b);
            split(b, tot, mid, b);
            recycle(mid);
            root = mergeTree(a, b);
        } else if (cmd[0] == 'M' && cmd[2] == 'K') {
            int pos, tot, c;
            io::readInt(pos); io::readInt(tot); io::readInt(c);
            int a, b, mid;
            split(root, pos - 1, a, b);
            split(b, tot, mid, b);
            applyCover(mid, c);
            root = mergeTree(a, mergeTree(mid, b));
        } else if (cmd[0] == 'R') {
            int pos, tot;
            io::readInt(pos); io::readInt(tot);
            int a, b, mid;
            split(root, pos - 1, a, b);
            split(b, tot, mid, b);
            applyRev(mid);
            root = mergeTree(a, mergeTree(mid, b));
        } else if (cmd[0] == 'G') {
            int pos, tot;
            io::readInt(pos); io::readInt(tot);
            int a, b, mid;
            split(root, pos - 1, a, b);
            split(b, tot, mid, b);
            printf("%d\n", p_sum[mid]);
            root = mergeTree(a, mergeTree(mid, b));
        } else {
            printf("%d\n", p_best[root]);
        }
    }
    return 0;
}
