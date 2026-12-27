#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000009LL;

long long mod_pow(long long a, long long e) {
    long long r = 1;
    while (e > 0) {
        if (e & 1) r = (r * a) % MOD;
        a = (a * a) % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    vector<int> n(T);
    vector<vector<int>> a(T);
    int max_total = 0;
    for (int i = 0; i < T; ++i) {
        cin >> n[i];
        a[i].resize(n[i]);
        int sum = 0;
        for (int j = 0; j < n[i]; ++j) {
            cin >> a[i][j];
            sum += a[i][j];
        }
        max_total = max(max_total, sum);
    }

    vector<long long> fact(max_total + 1), inv_fact(max_total + 1);
    fact[0] = 1;
    for (int i = 1; i <= max_total; ++i) fact[i] = (fact[i-1] * i) % MOD;
    inv_fact[max_total] = mod_pow(fact[max_total], MOD - 2);
    for (int i = max_total; i > 0; --i) inv_fact[i-1] = (inv_fact[i] * i) % MOD;

    for (int i = 0; i < T; ++i) {
        int total = 0;
        for (int x : a[i]) total += x;
        long long ans = fact[total];
        for (int x : a[i]) ans = (ans * inv_fact[x]) % MOD;
        cout << ans << '\n';
    }

    return 0;
}
