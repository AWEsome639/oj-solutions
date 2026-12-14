#include <bits/stdc++.h>
// 2183: count sequences length N whose product mod M equals x, mod 1004535809
// M prime; map product to additive group via primitive root, cyclic convolution + NTT.
using namespace std;

typedef long long ll;
const ll MOD = 1004535809;
const ll G = 3;

ll power(ll a, ll e, ll mod) {
    ll r = 1 % mod; a %= mod;
    while (e) {
        if (e & 1) r = r * a % mod;
        a = a * a % mod;
        e >>= 1;
    }
    return r;
}

void ntt(vector<ll>& a, bool invert) {
    int n = a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        ll w = power(G, (MOD - 1) / len, MOD);
        if (invert) w = power(w, MOD - 2, MOD);
        for (int i = 0; i < n; i += len) {
            ll wn = 1;
            for (int j = 0; j < len / 2; j++) {
                ll u = a[i + j], v = a[i + j + len / 2] * wn % MOD;
                a[i + j] = (u + v) % MOD;
                a[i + j + len / 2] = (u - v + MOD) % MOD;
                wn = wn * w % MOD;
            }
        }
    }
    if (invert) {
        ll inv = power(n, MOD - 2, MOD);
        for (ll& x : a) x = x * inv % MOD;
    }
}

int primitive_root(int M) {
    int phi = M - 1;
    vector<int> fac;
    int x = phi;
    for (int i = 2; (ll)i * i <= x; i++) {
        if (x % i == 0) {
            fac.push_back(i);
            while (x % i == 0) x /= i;
        }
    }
    if (x > 1) fac.push_back(x);
    for (int g = 2; g < M; g++) {
        bool ok = true;
        for (int f : fac)
            if (power(g, phi / f, M) == 1) { ok = false; break; }
        if (ok) return g;
    }
    return -1;
}

int main() {
    ll N;
    int M, x, Ssz;
    scanf("%lld %d %d %d", &N, &M, &x, &Ssz);
    vector<int> S(Ssz);
    for (int i = 0; i < Ssz; i++) scanf("%d", &S[i]);

    int g = primitive_root(M);
    int L = M - 1;
    vector<int> val2ind(M, -1);
    ll cur = 1;
    for (int i = 0; i < L; i++) {
        val2ind[cur] = i;
        cur = cur * g % M;
    }

    int len = 1;
    while (len < 2 * L) len <<= 1;
    vector<ll> base(len, 0);
    for (int s : S) {
        if (s == 0) continue; // product with 0 can never equal x != 0
        base[val2ind[s]] = 1;
    }

    // polynomial exponentiation with cyclic convolution mod L
    vector<ll> res(len, 0);
    res[0] = 1;

    auto conv = [&](vector<ll>& A, vector<ll>& B) {
        vector<ll> a = A, b = B;
        ntt(a, false); ntt(b, false);
        for (int i = 0; i < len; i++) a[i] = a[i] * b[i] % MOD;
        ntt(a, true);
        vector<ll> c(L, 0);
        for (int i = 0; i < len; i++) {
            int j = i % L;
            c[j] = (c[j] + a[i]) % MOD;
        }
        for (int i = 0; i < L; i++) A[i] = c[i];
        for (int i = L; i < len; i++) A[i] = 0;
    };

    ll e = N;
    while (e) {
        if (e & 1) conv(res, base);
        conv(base, base);
        e >>= 1;
    }

    printf("%lld\n", res[val2ind[x]]);
    return 0;
}
