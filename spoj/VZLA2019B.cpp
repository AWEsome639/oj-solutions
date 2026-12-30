#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;

    const long long MOD = 1000000007LL;
    int maxn = 2 * N;

    vector<long long> fact(maxn + 1, 1);
    for (int i = 1; i <= maxn; ++i) {
        fact[i] = fact[i - 1] * i % MOD;
    }

    long long ans = fact[maxn];
    ans = ans * fact[N] % MOD;
    ans = ans * fact[N] % MOD;

    long long inv2 = (MOD + 1) / 2;
    long long invPow2 = 1;
    for (int i = 0; i < N; ++i) {
        invPow2 = invPow2 * inv2 % MOD;
    }

    ans = ans * invPow2 % MOD;
    cout << ans << '\n';

    return 0;
}
