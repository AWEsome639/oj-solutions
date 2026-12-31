#include <bits/stdc++.h>
using namespace std;
typedef unsigned int u32;

static const int MAXN = 200015;
static int lc[MAXN], rc[MAXN], sz[MAXN];
static u32 pri[MAXN], s[11][MAXN];
static u32 val[MAXN];
static int ncnt = 0;

static const int K = 10;
static u32 C[11][11];
static u32 pwbuf[11];

static inline void pull(int x) {
    int a = lc[x], b = rc[x];
    int L = a ? sz[a] : 0;
    u32 p = 1;
    for (int i = 0; i <= K; i++) { pwbuf[i] = p; p *= (u32)(L + 1); }
    for (int k = 0; k <= K; k++) {
        u32 r = val[x] * pwbuf[k];
        if (a) r += s[k][a];
        if (b) {
            for (int j = 0; j <= k; j++) r += C[k][j] * pwbuf[k - j] * s[j][b];
        }
        s[k][x] = r;
    }
    sz[x] = L + 1 + (b ? sz[b] : 0);
}

static inline int newNode(u32 v) {
    int x = ++ncnt;
    lc[x] = rc[x] = 0;
    sz[x] = 1;
    val[x] = v;
    u32 seed = (u32)x * 2654435761u + 12345u;
    seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5;
    pri[x] = seed;
    for (int k = 0; k <= K; k++) s[k][x] = v;
    return x;
}

static void split(int root, int k, int &a, int &b) {
    if (!root) { a = b = 0; return; }
    if (sz[lc[root]] >= k) {
        split(lc[root], k, a, lc[root]);
        b = root; pull(b);
    } else {
        split(rc[root], k - sz[lc[root]] - 1, rc[root], b);
        a = root; pull(a);
    }
}

static int merge(int a, int b) {
    if (!a) return b;
    if (!b) return a;
    if (pri[a] > pri[b]) { rc[a] = merge(rc[a], b); pull(a); return a; }
    else { lc[b] = merge(a, lc[b]); pull(b); return b; }
}

static int build(u32 *arr, int l, int r) {
    if (l > r) return 0;
    int m = (l + r) >> 1;
    int x = newNode(arr[m]);
    int a = build(arr, l, m - 1);
    int b = build(arr, m + 1, r);
    lc[x] = a; rc[x] = b;
    pull(x);
    return x;
}

static char ibuf[1 << 26];
static size_t ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) { ilen = fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (!ilen) return -1; }
    return ibuf[ipos++];
}
static inline void skipws(int &c) { while (c == ' ' || c == '\n' || c == '\r' || c == '\t') c = gc(); }
static inline u32 readU32(int &c) {
    skipws(c);
    u32 r = 0;
    while (c >= '0' && c <= '9') { r = r * 10u + (u32)(c - '0'); c = gc(); }
    return r;
}
static inline int readInt(int &c) { return (int)readU32(c); }

int main() {
    for (int i = 0; i <= K; i++) { C[i][0] = C[i][i] = 1; for (int j = 1; j < i; j++) C[i][j] = C[i-1][j-1] + C[i-1][j]; }
    int c = gc();
    int N = readInt(c);
    static u32 arr[MAXN];
    for (int i = 0; i < N; i++) arr[i] = readU32(c);
    int root = build(arr, 0, N - 1);
    int Q = readInt(c);
    string out;
    out.reserve(1 << 20);
    char num[16];
    for (int qi = 0; qi < Q; qi++) {
        int ch; skipws(c); ch = c; c = gc();
        if (ch == 'I' || ch == 'i') {
            int pos = readInt(c); u32 v = readU32(c);
            int a, b; split(root, pos, a, b);
            root = merge(merge(a, newNode(v)), b);
        } else if (ch == 'D' || ch == 'd') {
            int pos = readInt(c);
            int a, b, d; split(root, pos, a, b); split(b, 1, d, b);
            root = merge(a, b);
        } else if (ch == 'R' || ch == 'r') {
            int pos = readInt(c); u32 v = readU32(c);
            int a, b, d, e; split(root, pos, a, b); split(b, 1, d, e);
            val[d] = v;
            for (int k = 0; k <= K; k++) s[k][d] = v;
            root = merge(a, merge(d, e));
        } else {
            int l = readInt(c), r = readInt(c), k = readInt(c);
            int a, b, d; split(root, l, a, b); split(b, r - l + 1, d, b);
            u32 ans = d ? s[k][d] : 0u;
            root = merge(a, merge(d, b));
            int len = 0;
            if (ans == 0) num[len++] = '0';
            while (ans) { num[len++] = (char)('0' + ans % 10u); ans /= 10u; }
            while (len) out.push_back(num[--len]);
            out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
