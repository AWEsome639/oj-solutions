#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const ll MOD = 1000000009LL;

// Fast modular exponentiation
ll mod_pow(ll base, ll exp) {
    ll result = 1 % MOD;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1LL) {
            result = result * base % MOD;
        }
        base = base * base % MOD;
        exp >>= 1LL;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;

    while (t--) {
        ll n;
        cin >> n;

        // The number of rooted labeled trees on n vertices is n^(n-1)
        if (n == 0) {
            cout << 0 << '\n';
        } else {
            cout << mod_pow(n, n - 1) << '\n';
        }
    }

    return 0;
}
