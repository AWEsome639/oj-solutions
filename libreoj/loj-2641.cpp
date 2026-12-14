#include <bits/stdc++.h>
using namespace std;

static const int FSBUF = 1 << 20;
static char fsbuf[FSBUF];
static int fspos = 0, fslen = 0;
static inline int fsRead() {
    if (fspos >= fslen) {
        fslen = (int)fread(fsbuf, 1, FSBUF, stdin);
        fspos = 0;
        if (fslen <= 0) return -1;
    }
    return fsbuf[fspos++];
}
static inline long long fsLL() {
    int c;
    do { c = fsRead(); if (c == -1) return 0; } while (c <= ' ');
    int sgn = 1;
    if (c == '-') { sgn = -1; c = fsRead(); }
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = fsRead(); }
    return v * sgn;
}
static inline int fsInt() { return (int)fsLL(); }

typedef long long ll;
typedef unsigned long long ull;

ull mulmod(ull a, ull b, ull m) {
    return (ull)((__uint128_t)a * b % m);
}
ull powmod(ull a, ull e, ull m) {
    ull r = 1 % m;
    while (e) {
        if (e & 1) r = mulmod(r, a, m);
        a = mulmod(a, a, m);
        e >>= 1;
    }
    return r;
}
bool miller_rabin(ull n) {
    if (n < 2) return false;
    for (ull p : {2,3,5,7,11,13,17,19,23,29,31,37}) {
        if (n % p == 0) return n == p;
    }
    ull d = n - 1; int r = 0;
    while ((d & 1) == 0) { d >>= 1; r++; }
    for (ull a : {2,3,5,7,11,13,17,19,23,29,31,37}) {
        ull x = powmod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool ok = false;
        for (int i = 0; i < r - 1; i++) {
            x = mulmod(x, x, n);
            if (x == n - 1) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}
ull mygcd(ull a, ull b) { while (b) { ull t = a % b; a = b; b = t; } return a; }
ull pollard_rho(ull n) {
    if (n % 2 == 0) return 2;
    ull c = rand() % (n - 1) + 1;
    ull x = rand() % (n - 1) + 1, y = x;
    ull d = 1;
    auto f = [&](ull v) { return (mulmod(v, v, n) + c) % n; };
    while (d == 1) {
        x = f(x);
        y = f(f(y));
        ull diff = x > y ? x - y : y - x;
        d = mygcd(diff, n);
    }
    return d;
}
void factorize(ull n, map<ull, int> &fac) {
    if (n == 1) return;
    if (miller_rabin(n)) { fac[n]++; return; }
    ull d = n;
    while (d == n) d = pollard_rho(n);
    factorize(d, fac);
    factorize(n / d, fac);
}

ll mulMod(ll a, ll b, ll mod) {
    a %= mod; if (a < 0) a += mod;
    b %= mod; if (b < 0) b += mod;
    return (ll)((__int128)a * b % mod);
}
ll modInverse(ll a, ll mod) {
    __int128 t = 0, newt = 1;
    ll r = mod, newr = a % mod;
    while (newr != 0) {
        ll q = r / newr;
        ll tmp = r - q * newr; r = newr; newr = tmp;
        __int128 tmp2 = t - (__int128)q * newt; t = newt; newt = tmp2;
    }
    t %= mod;
    if (t < 0) t += mod;
    return (ll)t;
}

int n, m, k;
vector<ll> bvec;
vector<vector<ll>> apos;

int main() {
    srand(12345);
    n = fsInt(); m = fsInt(); k = fsInt();
    bvec.resize(m + 1);
    for (int j = 1; j <= m; j++) bvec[j] = fsLL();
    apos.assign(n + 1, vector<ll>(m + 1));
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) apos[i][j] = fsLL();
    }

    while (k--) {
        int x = fsInt();
        ll M = fsLL();
        map<ull, int> fac;
        factorize((ull)M, fac);

        bool bad = false;
        vector<ull> ps;
        for (auto &pr : fac) ps.push_back(pr.first);

        vector<int> vp(ps.size(), 0), vq(ps.size(), 0);
        for (size_t t = 0; t < ps.size(); t++) {
            ull p = ps[t];
            for (int j = 1; j <= m; j++) {
                ll v = bvec[j];
                while (v % (ll)p == 0) { vp[t]++; v /= (ll)p; }
            }
            for (int j = 1; j <= m; j++) {
                ll v = apos[x][j];
                while (v % (ll)p == 0) { vq[t]++; v /= (ll)p; }
            }
            if (vq[t] > vp[t]) bad = true;
        }
        if (bad) { cout << -1 << "\n"; continue; }

        vector<ll> bb = bvec, aa = apos[x];
        for (size_t t = 0; t < ps.size(); t++) {
            ull p = ps[t];
            int c = min(vp[t], vq[t]);
            for (int j = 1; j <= m && c > 0; j++)
                while (c > 0 && bb[j] % (ll)p == 0) { bb[j] /= (ll)p; c--; }
            c = min(vp[t], vq[t]);
            for (int j = 1; j <= m && c > 0; j++)
                while (c > 0 && aa[j] % (ll)p == 0) { aa[j] /= (ll)p; c--; }
        }

        ll pmod = 1, qmod = 1;
        for (int j = 1; j <= m; j++) {
            pmod = mulMod(pmod, bb[j] % M, M);
            qmod = mulMod(qmod, aa[j] % M, M);
        }
        ll inv = modInverse(qmod, M);
        cout << mulMod(pmod, inv, M) << "\n";
    }
    return 0;
}
