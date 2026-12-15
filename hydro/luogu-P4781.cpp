#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 998244353;

long long mod_pow(long long a, long long e) {
    long long r = 1 % MOD;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long k;
    cin >> n >> k;

    vector<long long> x(n), y(n);
    for (int i = 0; i < n; ++i) {
        cin >> x[i] >> y[i];
    }

    for (int i = 0; i < n; ++i) {
        if (x[i] == k) {
            cout << y[i] % MOD << '\n';
            return 0;
        }
    }

    long long total = 1;
    for (int i = 0; i < n; ++i) {
        total = total * ((k - x[i] + MOD) % MOD) % MOD;
    }

    long long ans = 0;
    for (int i = 0; i < n; ++i) {
        long long denom = 1;
        for (int j = 0; j < n; ++j) {
            if (i == j) continue;
            denom = denom * ((x[i] - x[j] + MOD) % MOD) % MOD;
        }

        long long term = y[i] % MOD;
        term = term * total % MOD;
        term = term * mod_pow((k - x[i] + MOD) % MOD, MOD - 2) % MOD;
        term = term * mod_pow(denom, MOD - 2) % MOD;

        ans += term;
        if (ans >= MOD) ans -= MOD;
    }

    cout << ans % MOD << '\n';
    return 0;
}
