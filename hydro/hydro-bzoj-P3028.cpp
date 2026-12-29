#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 10007;
static ll modpow(ll a, ll e) {
    ll r = 1 % MOD;
    a %= MOD;
    while (e > 0) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    if (!(cin >> s)) return 0;
    ll n = 0;
    for (char c : s) {
        if (c >= '0' && c <= '9') n = (n * 10 + (c - '0')) % MOD;
    }
    ll a = n, b = (n + 1) % MOD, c = (n + 2) % MOD;
    ll num = a * b % MOD * c % MOD;
    ll inv6 = modpow(6, MOD - 2);
    ll ans = num * inv6 % MOD;
    cout << ans % MOD << "\n";
    return 0;
}
