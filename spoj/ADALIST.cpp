#include <bits/stdc++.h>
namespace io {
    static const int BS = 1 << 16;
    static char buf[BS];
    static int len = 0, pos = 0;
    inline int gc() {
        if (pos >= len) { len = (int)fread(buf, 1, BS, stdin); pos = 0; if (len <= 0) return -1; }
        return buf[pos++];
    }
    inline bool readInt(long long &out) {
        int c = gc();
        while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
        if (c == -1) return false;
        bool neg = false;
        if (c == '-') { neg = true; c = gc(); }
        long long v = 0;
        while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
        out = neg ? -v : v;
        return true;
    }
}
static const int MAXN = 600005;
static int lc[MAXN], rc[MAXN], sz[MAXN];
static long long val[MAXN];
static unsigned pri[MAXN];
static unsigned seedState = 881726454u;
static inline unsigned nextRand() {
    seedState ^= seedState << 13;
    seedState ^= seedState >> 17;
    seedState ^= seedState << 5;
    return seedState;
}
static int cnt = 0;
static inline int sizeOf(int x) { return x ? sz[x] : 0; }
static inline void pull(int x) { if (x) sz[x] = 1 + sizeOf(lc[x]) + sizeOf(rc[x]); }
static int buildNode(long long v) {
    int id = ++cnt;
    lc[id] = rc[id] = 0; sz[id] = 1; val[id] = v; pri[id] = nextRand();
    return id;
}
static void splitFirst(int x, int k, int &a, int &b) {
    if (!x) { a = b = 0; return; }
    if (sizeOf(lc[x]) >= k) { splitFirst(lc[x], k, a, lc[x]); pull(x); b = x; }
    else { splitFirst(rc[x], k - sizeOf(lc[x]) - 1, rc[x], b); pull(x); a = x; }
}
static int mergeTreap(int a, int b) {
    if (!a) return b;
    if (!b) return a;
    if (pri[a] > pri[b]) { rc[a] = mergeTreap(rc[a], b); pull(a); return a; }
    lc[b] = mergeTreap(a, lc[b]); pull(b); return b;
}
int main() {
    long long n64, q64;
    if (!io::readInt(n64)) return 0;
    if (!io::readInt(q64)) return 0;
    int n = (int)n64, q = (int)q64;
    int root = 0;
    for (int i = 0; i < n; i++) {
        long long v; io::readInt(v);
        root = mergeTreap(root, buildNode(v));
    }
    for (int qi = 0; qi < q; qi++) {
        long long a; io::readInt(a);
        if (a == 1) {
            long long k, x; io::readInt(k); io::readInt(x);
            int left = 0, right = 0;
            splitFirst(root, (int)k - 1, left, right);
            root = mergeTreap(mergeTreap(left, buildNode(x)), right);
        } else if (a == 2) {
            long long k; io::readInt(k);
            int left = 0, mid = 0, right = 0;
            splitFirst(root, (int)k - 1, left, mid);
            int drop = 0;
            splitFirst(mid, 1, drop, right);
            root = mergeTreap(left, right);
        } else {
            long long k; io::readInt(k);
            int cur = root; int kk = (int)k;
            while (cur) {
                int ls = sizeOf(lc[cur]);
                if (kk == ls + 1) break;
                if (kk <= ls) cur = lc[cur];
                else { kk -= ls + 1; cur = rc[cur]; }
            }
            printf("%lld\n", cur ? val[cur] : -1LL);
        }
    }
    return 0;
}
