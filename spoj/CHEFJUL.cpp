#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;
typedef unsigned long long ull;
static const int BASE9 = 1000000000;
struct DSU {
    vector<int> p;
    DSU(int n) : p(n) { iota(p.begin(), p.end(), 0); }
    int find(int x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; } return x; }
    bool unite(int a, int b) { a = find(a); b = find(b); if (a == b) return false; p[b] = a; return true; }
};
static ll modpow(ll a, ll e, ll mod) {
    ll r = 1 % mod;
    while (e > 0) { if (e & 1) r = (ll)((i128)r * a % mod); a = (ll)((i128)a * a % mod); e >>= 1; }
    return r;
}
struct Big {
    vector<ull> d; // base 1e9 little endian
    Big(ull x = 0) { while (x) { d.push_back(x % BASE9); x /= BASE9; } }
};
static ull modBigSmall(const Big &b, ull p) {
    ull r = 0;
    for (int i = (int)b.d.size() - 1; i >= 0; --i) r = (ull)(((i128)r * BASE9 + b.d[i]) % p);
    return r;
}
static void mulBigSmall(Big &b, ull p) {
    ull carry = 0;
    for (size_t i = 0; i < b.d.size(); ++i) {
        i128 cur = (i128)b.d[i] * p + carry;
        b.d[i] = (ull)(cur % BASE9);
        carry = (ull)(cur / BASE9);
    }
    while (carry) { b.d.push_back(carry % BASE9); carry /= BASE9; }
}
static void addBigMulSmall(Big &x, const Big &m, ull t) {
    if (t == 0) return;
    if (x.d.size() < m.d.size()) x.d.resize(m.d.size(), 0);
    ull carry = 0;
    size_t i = 0;
    for (; i < m.d.size(); ++i) {
        i128 cur = (i128)m.d[i] * t + x.d[i] + carry;
        x.d[i] = (ull)(cur % BASE9);
        carry = (ull)(cur / BASE9);
    }
    while (carry) {
        if (i >= x.d.size()) x.d.push_back(0);
        i128 cur = (i128)x.d[i] + carry;
        x.d[i] = (ull)(cur % BASE9);
        carry = (ull)(cur / BASE9);
        ++i;
    }
}
static string bigToString(const Big &b) {
    if (b.d.empty()) return "0";
    string s = to_string(b.d.back());
    char buf[16];
    for (int i = (int)b.d.size() - 2; i >= 0; --i) { snprintf(buf, sizeof(buf), "%09llu", b.d[i]); s += buf; }
    return s;
}
static ll detMod(const vector<vector<ll>> &mat, ll p) {
    int n = (int)mat.size();
    if (n == 0) return 1 % p;
    vector<vector<ll>> a(n, vector<ll>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) { ll v = mat[i][j] % p; if (v < 0) v += p; a[i][j] = v; }
    ll det = 1 % p;
    for (int i = 0; i < n; ++i) {
        int piv = i;
        while (piv < n && a[piv][i] == 0) ++piv;
        if (piv == n) return 0;
        if (piv != i) { swap(a[piv], a[i]); det = (p - det) % p; }
        ll pv = a[i][i];
        det = (ll)((i128)det * pv % p);
        ll inv = modpow(pv, p - 2, p);
        for (int r = i + 1; r < n; ++r) {
            if (a[r][i] == 0) continue;
            ll fac = (ll)((i128)a[r][i] * inv % p);
            for (int c = i; c < n; ++c) {
                ll sub = (ll)((i128)fac * a[i][c] % p);
                a[r][c] -= sub;
                if (a[r][c] < 0) a[r][c] += p;
            }
        }
    }
    return det % p;
}
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    const ll primes[5] = {1000000007LL, 1000000009LL, 998244353LL, 1004535809LL, 469762049LL};
    string out;
    while (t--) {
        int n;
        scanf("%d", &n);
        vector<string> g(n);
        for (int i = 0; i < n; ++i) cin >> g[i];
        int p;
        scanf("%d", &p);
        vector<pair<int,int>> fav(p);
        DSU dsu(n);
        bool cycle = false;
        for (int i = 0; i < p; ++i) {
            int a, b;
            scanf("%d %d", &a, &b);
            --a; --b;
            fav[i] = {a, b};
            if (!dsu.unite(a, b)) cycle = true;
        }
        if (cycle) { out += "0\n"; continue; }
        vector<int> rootId(n, -1);
        int K = 0;
        vector<int> comp(n);
        for (int i = 0; i < n; ++i) {
            int r = dsu.find(i);
            if (rootId[r] == -1) rootId[r] = K++;
            comp[i] = rootId[r];
        }
        if (K == 1) { out += "1\n"; continue; }
        vector<vector<ll>> L(K, vector<ll>(K, 0));
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                if (g[i][j] != '1') continue;
                int u = comp[i], v = comp[j];
                if (u == v) continue;
                L[u][u]++; L[v][v]++; L[u][v]--; L[v][u]--;
            }
        }
        int m = K - 1;
        vector<vector<ll>> minor(m, vector<ll>(m));
        for (int i = 0; i < m; ++i) for (int j = 0; j < m; ++j) minor[i][j] = L[i][j];
        Big X(0), M(1);
        for (int pi = 0; pi < 5; ++pi) {
            ll pr = primes[pi];
            ll r = detMod(minor, pr);
            ull xmod = modBigSmall(X, (ull)pr);
            ull mmod = modBigSmall(M, (ull)pr);
            ll invM = modpow((ll)mmod, pr - 2, pr);
            ll diff = (r - (ll)xmod) % pr;
            if (diff < 0) diff += pr;
            ull tt = (ull)((i128)diff * invM % pr);
            addBigMulSmall(X, M, tt);
            mulBigSmall(M, (ull)pr);
        }
        out += bigToString(X);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
