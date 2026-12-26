#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const int MOD = 998244353;
static const int BUFSIZE = 1 << 20;
static char ibuf[BUFSIZE];
static int ipos = 0, ilen = 0;

static int readInt() {
    if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return 0; }
    char c;
    do {
        c = ibuf[ipos++];
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return 0; }
    } while (c <= ' ');
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) break; }
        c = ibuf[ipos++];
    }
    return x;
}

static ll modpow(ll a, ll e) {
    ll r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    int k1 = readInt(), k2 = readInt(), n = readInt(), a = readInt(), b = readInt();
    if (n <= 0) return 0;
    vector<int> invfact(n + 1);
    ll factN = 1;
    for (int i = 2; i <= n; i++) factN = factN * i % MOD;
    invfact[n] = (int)modpow(factN, MOD - 2);
    for (int i = n; i >= 1; i--) invfact[i - 1] = (int)((ll)invfact[i] * i % MOD);
    ll N = n - 1;
    ll T = 0, S = 0;
    if (k1 >= k2) {
        for (ll x = 0; x * k1 <= N; x++) {
            ll rem = N - x * k1;
            if (rem % k2) continue;
            ll y = rem / k2;
            ll l = n - x - y;
            ll term = (ll)invfact[x] * invfact[y] % MOD * invfact[l] % MOD;
            ll score = ((ll)a * x + (ll)b * y) % MOD;
            T += term; if (T >= MOD) T -= MOD;
            S = (S + term * score) % MOD;
        }
    } else {
        for (ll y = 0; y * k2 <= N; y++) {
            ll rem = N - y * k2;
            if (rem % k1) continue;
            ll x = rem / k1;
            ll l = n - x - y;
            ll term = (ll)invfact[x] * invfact[y] % MOD * invfact[l] % MOD;
            ll score = ((ll)a * x + (ll)b * y) % MOD;
            T += term; if (T >= MOD) T -= MOD;
            S = (S + term * score) % MOD;
        }
    }
    if (T == 0) { printf("0\n"); return 0; }
    ll ans = S * modpow(T, MOD - 2) % MOD;
    printf("%lld\n", ans);
    return 0;
}
