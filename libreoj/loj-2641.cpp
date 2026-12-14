#include <bits/stdc++.h>
using namespace std;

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

ll extgcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    ll x1, y1;
    ll g = extgcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

int n, m, k;
vector<ll> bvec;
vector<vector<ll>> apos;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    srand(12345);
    cin >> n >> m >> k;
    bvec.resize(m + 1);
    for (int j = 1; j <= m; j++) cin >> bvec[j];
    apos.assign(n + 1, vector<ll>(m + 1));
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) cin >> apos[i][j];
    }

    while (k--) {
        int x;
        ll M;
        cin >> x >> M;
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
            pmod = pmod * (bb[j] % M) % M;
            qmod = qmod * (aa[j] % M) % M;
        }
        ll inv, y;
        extgcd(qmod, M, inv, y);
        inv = (inv % M + M) % M;
        cout << pmod * inv % M << "\n";
    }
    return 0;
}
