#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const ll MOD = 100003;

// Fast modular exponentiation
ll mod_pow(ll base, ll exp) {
    base %= MOD;
    ll result = 1 % MOD;
    while (exp > 0) {
        if (exp & 1) {
            result = result * base % MOD;
        }
        base = base * base % MOD;
        exp >>= 1;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll m, n;
    cin >> m >> n;

    // Total number of assignments
    ll total = mod_pow(m % MOD, n);

    // Assignments where no two adjacent rooms share the same religion
    ll safe = (m % MOD) * mod_pow((m - 1 + MOD) % MOD, n - 1) % MOD;

    ll answer = (total - safe) % MOD;
    if (answer < 0) {
        answer += MOD;
    }

    cout << answer << '\n';
    return 0;
}
