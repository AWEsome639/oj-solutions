#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct FastIn {
    static const int SZ = 1 << 20;
    char buf[SZ];
    int p, n;
    FastIn() : p(0), n(0) {}
    inline char gc() {
        if (p >= n) { n = (int)fread(buf, 1, SZ, stdin); p = 0; if (n <= 0) return 0; }
        return buf[p++];
    }
    bool nextToken(char *dst) {
        char c = gc();
        while (c && c <= ' ') c = gc();
        if (!c) return false;
        while (c > ' ') { *dst++ = c; c = gc(); }
        *dst = 0;
        return true;
    }
} fin;

struct FastOut {
    static const int SZ = 1 << 20;
    char buf[SZ];
    int p;
    FastOut() : p(0) {}
    ~FastOut() { flush(); }
    inline void flush() { if (p) { fwrite(buf, 1, p, stdout); p = 0; } }
    inline void putc_(char c) { if (p >= SZ) flush(); buf[p++] = c; }
    void writeLL(ll x) {
        if (x == 0) { putc_('0'); return; }
        if (x < 0) { putc_('-'); x = -x; }
        char t[24]; int k = 0;
        while (x > 0) { t[k++] = (char)('0' + x % 10); x /= 10; }
        while (k > 0) putc_(t[--k]);
    }
} fout;

static ll gcdll(ll a, ll b) {
    a = llabs(a); b = llabs(b);
    while (b) { ll t = a % b; a = b; b = t; }
    return a;
}

static int N, N2;
static vector<ll> a;

static void fwht() {
    for (int len = 1; len < N2; len <<= 1) {
        for (int i = 0; i < N2; i += 2 * len) {
            for (int j = i; j < i + len; ++j) {
                ll u = a[j], v = a[j + len];
                a[j] = u + v;
                a[j + len] = u - v;
            }
        }
    }
}

static bool cmp(int x, int y) {
    int d = x ^ y;
    if (!d) return false;
    int low = d & -d;
    int i = 0;
    while ((1 << i) != low) ++i;
    if (x & low) return (y >> (i + 1)) != 0;
    return (x >> (i + 1)) == 0;
}

int main() {
    char tok[64];
    if (!fin.nextToken(tok)) return 0;
    N = atoi(tok);
    N2 = 1 << N;
    a.assign(N2, 0);
    char s[32], r[32];
    for (int row = 0; row < N2; ++row) {
        fin.nextToken(s);
        fin.nextToken(r);
        int mask = 0;
        for (int i = 0; i < N; ++i) if (s[i] == '-') mask |= 1 << i;
        ll val = 0;
        bool neg = false;
        int pos = 0;
        if (r[pos] == '-') { neg = true; ++pos; }
        else if (r[pos] == '+') { ++pos; }
        ll intPart = 0;
        while (r[pos] && r[pos] != '.') { intPart = intPart * 10 + (r[pos] - '0'); ++pos; }
        ll frac = 0;
        int digits = 0;
        if (r[pos] == '.') {
            ++pos;
            while (r[pos]) { frac = frac * 10 + (r[pos] - '0'); ++pos; ++digits; }
        }
        while (digits < 2) { frac *= 10; ++digits; }
        val = intPart * 100 + frac;
        if (neg) val = -val;
        a[mask] = val;
    }
    fwht();
    ll denom = 100LL * N2;
    vector<int> order(N2);
    for (int i = 0; i < N2; ++i) order[i] = i;
    sort(order.begin(), order.end(), cmp);
    for (int idx = 0; idx < N2; ++idx) {
        int mask = order[idx];
        ll num = a[mask];
        if (num == 0) continue;
        ll g = gcdll(num, denom);
        num /= g;
        ll den = denom / g;
        fout.writeLL(num);
        if (den != 1) {
            fout.putc_('/');
            fout.writeLL(den);
        }
        if (mask != 0) {
            fout.putc_(' ');
            for (int i = 0; i < N; ++i) {
                if ((mask >> i) & 1) {
                    fout.putc_('x');
                    fout.writeLL(i + 1);
                }
            }
        }
        fout.putc_('\n');
    }
    return 0;
}
