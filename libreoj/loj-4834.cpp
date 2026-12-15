#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
static const int M = 500000;
static const int LOG = 19;
static ull G[M + 2];
static ull st[LOG][M + 2];
static int lg2_[M + 2];
static char buf[1 << 20];
static int bufLen = 0, bufPos = 0;
static inline int gc() {
    if (bufPos == bufLen) { bufLen = (int)fread(buf, 1, sizeof(buf), stdin); bufPos = 0; if (bufLen <= 0) return 0; }
    return buf[bufPos++];
}
static inline ll rdll() {
    int c; do { c = gc(); } while (c <= ' ' && c);
    ll x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
static inline ull gd(ull a, ull b) {
    if (a == 0) return b;
    if (b == 0) return a;
    if (a == b) return a;
    if (a == 1 || b == 1) return 1;
    while (b) { ull t = a % b; a = b; b = t; if (a == 1) return 1; }
    return a;
}
int main() {
    int n = (int)rdll();
    if (n <= 0) return 0;
    ull u1 = 0, v1 = 0, gall = 0;
    for (int i = 0; i < n; ++i) {
        ll aa = rdll(), bb = rdll();
        ull u = (ull)min(aa, bb), v = (ull)max(aa, bb);
        if (i == 0) { u1 = u; v1 = v; }
        ull g = G[u];
        G[u] = g ? gd(g, v) : v;
        gall = gall ? gd(gall, v) : v;
    }
    if (gall > (ull)M) { printf("%llu\n", gall); return 0; }
    for (int i = 1; i <= M; ++i) st[0][i] = G[i];
    for (int k = 1; k < LOG; ++k) {
        int half = 1 << (k - 1), len = 1 << k;
        int lim = M - len + 1;
        if (lim <= 0) break;
        const ull* prev = st[k - 1];
        ull* cur = st[k];
        for (int i = 1; i <= lim; ++i) cur[i] = gd(prev[i], prev[i + half]);
    }
    lg2_[1] = 0;
    for (int i = 2; i <= M; ++i) lg2_[i] = lg2_[i >> 1] + 1;
    for (int d = M; d >= 2; --d) {
        if (u1 % (ull)d != 0 && v1 % (ull)d != 0) continue;
        bool ok = true;
        for (int l = 1; l <= M; l += d) {
            int r = l + d - 2;
            if (r > M) r = M;
            if (l > r) continue;
            int len = r - l + 1;
            int k = lg2_[len];
            ull g = gd(st[k][l], st[k][r - (1 << k) + 1]);
            if (g % (ull)d != 0) { ok = false; break; }
        }
        if (ok) { printf("%d\n", d); return 0; }
    }
    printf("1\n");
    return 0;
}
