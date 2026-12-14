#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const ll MOD = 1000000007LL;

ll mod_pow(ll base, unsigned long long exp) {
    ll result = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1ULL) result = result * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll w;
    unsigned long long n, k;
    cin >> w >> n >> k;

    ll inv2 = (MOD + 1) / 2;
    ll ans = (w % MOD) * mod_pow(inv2, k) % MOD;

    cout << ans << '\n';
    return 0;
}
