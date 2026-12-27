#include <bits/stdc++.h>
// PALACE - Accomodate the palace
// For each N, output 2^((N-1)^2) % 98777

using namespace std;
typedef long long ll;
const ll MOD = 98777;

// Fast modular exponentiation: computes (base^exp) % mod
ll modpow(ll base, __int128 exp, ll mod) {
    ll res = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) res = res * base % mod;
        base = base * base % mod;
        exp >>= 1;
    }
    return res;
}

int main() {
    int K;
    scanf("%d", &K);
    while (K--) {
        ll N;
        scanf("%lld", &N);
        __int128 e = (__int128)(N - 1) * (N - 1);
        ll ans = modpow(2, e, MOD);
        printf("%lld\n", ans);
    }
    return 0;
}
