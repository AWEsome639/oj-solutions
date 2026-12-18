#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;

/* ---------- fast input ---------- */
static char ibuf[1 << 25];
static int ipos = 0;
static int ilen = 0;

static int gc(void) {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static bool readInt(ll &out) {
    int c = gc();
    while (c != -1 && c <= ' ') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    ll v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + (c - '0');
        c = gc();
    }
    out = neg ? -v : v;
    return true;
}

/* ---------- output ---------- */
static char obuf[1 << 25];
static int opos = 0;

static void flushOut(void) {
    if (opos > 0) {
        fwrite(obuf, 1, (size_t)opos, stdout);
        opos = 0;
    }
}

static void putInt(ll v) {
    if (opos > (1 << 25) - 32) flushOut();
    if (v == 0) { obuf[opos++] = '0'; return; }
    char tmp[24];
    int t = 0;
    while (v > 0) { tmp[t++] = (char)('0' + (int)(v % 10)); v /= 10; }
    while (t > 0) obuf[opos++] = tmp[--t];
}

/* ---------- modular arithmetic ---------- */
static ll powMod(ll a, ll e, ll mod) {
    a %= mod;
    if (a < 0) a += mod;
    ll r = 1 % mod;
    while (e > 0) {
        if (e & 1) r = (ll)((ull)r * (ull)a % (ull)mod);
        a = (ll)((ull)a * (ull)a % (ull)mod);
        e >>= 1;
    }
    return r;
}

/* ---------- NTT ---------- */
static void ntt(vector<int> &a, bool invert, int mod, int root) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int half = len >> 1;
        ll w = powMod(root, (mod - 1) / len, mod);
        if (invert) w = powMod(w, mod - 2, mod);
        for (int i = 0; i < n; i += len) {
            ll wn = 1;
            int *p0 = a.data() + i;
            for (int j = 0; j < half; ++j) {
                ll u = p0[j];
                ll v = (ll)((ull)p0[j + half] * (ull)wn % (ull)mod);
                ll x = u + v;
                if (x >= mod) x -= mod;
                ll y = u - v;
                if (y < 0) y += mod;
                p0[j] = (int)x;
                p0[j + half] = (int)y;
                wn = (ll)((ull)wn * (ull)w % (ull)mod);
            }
        }
    }
    if (invert) {
        ll ninv = powMod((ll)n, mod - 2, mod);
        for (int i = 0; i < n; ++i) a[i] = (int)((ull)a[i] * (ull)ninv % (ull)mod);
    }
}

static vector<int> convolveMod(const vector<ll> &a, const vector<ll> &b, int mod, int root) {
    int need = (int)a.size() + (int)b.size() - 1;
    int n = 1;
    while (n < need) n <<= 1;
    vector<int> fa(n, 0), fb(n, 0);
    for (size_t i = 0; i < a.size(); ++i) fa[i] = (int)(a[i] % mod);
    for (size_t i = 0; i < b.size(); ++i) fb[i] = (int)(b[i] % mod);
    ntt(fa, false, mod, root);
    ntt(fb, false, mod, root);
    for (int i = 0; i < n; ++i) fa[i] = (int)((ull)fa[i] * (ull)fb[i] % (ull)mod);
    ntt(fa, true, mod, root);
    fa.resize(need);
    return fa;
}

int main() {
    ll n = 0, m = 0, p = 0;
    if (!readInt(n)) return 0;
    readInt(m);
    readInt(p);

    int lenA = (int)n + 1;
    int lenB = (int)m + 1;
    vector<ll> a(lenA), b(lenB);
    for (int i = 0; i < lenA; ++i) {
        readInt(a[i]);
        a[i] %= p;
    }
    for (int i = 0; i < lenB; ++i) {
        readInt(b[i]);
        b[i] %= p;
    }

    const int P1 = 998244353;
    const int P2 = 1004535809;
    const int P3 = 469762049;
    const int G = 3;

    vector<int> r1 = convolveMod(a, b, P1, G);
    vector<int> r2 = convolveMod(a, b, P2, G);
    vector<int> r3 = convolveMod(a, b, P3, G);

    ll invP1 = powMod(P1 % P2, P2 - 2, P2);              /* inverse of P1 modulo P2 */
    ll P1P2modP3 = (ll)((lll)P1 * P2 % P3);              /* P1*P2 modulo P3 */
    ll invP1P2 = powMod(P1P2modP3, P3 - 2, P3);          /* inverse of P1*P2 modulo P3 */
    ll P1P2modP = (ll)((lll)P1 * P2 % p);                /* P1*P2 modulo p */

    int total = lenA + lenB - 1;
    for (int i = 0; i < total; ++i) {
        ll v1 = r1[i];
        ll v2 = r2[i];
        ll v3 = r3[i];

        ll d1 = v2 - v1;
        if (d1 < 0) d1 += P2;
        ll t1 = (ll)((lll)d1 * invP1 % P2);

        lll x12 = (lll)v1 + (lll)P1 * t1;                /* exact value modulo P1*P2 */
        ll modP3 = (ll)(x12 % P3);

        ll d2 = v3 - modP3;
        if (d2 < 0) d2 += P3;
        ll t2 = (ll)((lll)d2 * invP1P2 % P3);

        ll res = (ll)(x12 % p);
        res = (res + (ll)((lll)P1P2modP * t2 % p)) % p;

        if (i) obuf[opos++] = ' ';
        putInt(res);
    }
    obuf[opos++] = '\n';
    flushOut();
    return 0;
}
