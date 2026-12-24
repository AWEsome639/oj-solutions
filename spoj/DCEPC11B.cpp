#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;
static ll modpow(ll a, ll e, ll mod) {
    ll r = 1 % mod;
    a %= mod;
    while (e > 0) {
        if (e & 1) r = (ll)((i128)r * a % mod);
        a = (ll)((i128)a * a % mod);
        e >>= 1;
    }
    return r;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        ll N, P;
        scanf("%lld %lld", &N, &P);
        if (N >= P) { out += "0\n"; continue; }
        ll prod = 1 % P;
        for (ll i = N + 1; i <= P - 1; ++i) prod = (ll)((i128)prod * (i % P) % P);
        // (P-1)! = prod * N! == -1 (mod P)
        ll inv = modpow(prod, P - 2, P);
        ll ans = (ll)((i128)((P - 1) % P) * inv % P);
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
