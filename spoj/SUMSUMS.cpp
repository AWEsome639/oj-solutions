#include <bits/stdc++.h>
using namespace std;

const long long MOD = 98765431LL;

pair<long long, long long> geom(long long r, long long n) {
    if (n == 0) return {1LL, 0LL};
    if (n % 2 == 1) {
        auto res = geom(r, n - 1);
        long long p = res.first;
        long long s = res.second;
        return { (p * r) % MOD, (s + p) % MOD };
    } else {
        auto res = geom(r, n / 2);
        long long p = res.first;
        long long s = res.second;
        long long p2 = (p * p) % MOD;
        long long s2 = (s * (1 + p)) % MOD;
        return { p2, s2 };
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long T;
    cin >> N >> T;

    vector<long long> C(N);
    long long S0 = 0;
    for (int i = 0; i < N; ++i) {
        cin >> C[i];
        S0 = (S0 + C[i]) % MOD;
    }

    long long r = (MOD - (N - 1)) % MOD; // -(N-1) mod MOD

    auto res = geom(r, T);
    long long G = res.second; // sum_{k=0}^{T-1} r^k

    long long sign = (T % 2 == 0) ? 1LL : -1LL;
    long long factor = (T % 2 == 0) ? -1LL : 1LL;

    long long c = (S0 * factor) % MOD;
    c = (c * G) % MOD;
    if (c < 0) c += MOD;

    for (int i = 0; i < N; ++i) {
        long long ans = (sign * C[i]) % MOD;
        ans = (ans + c) % MOD;
        if (ans < 0) ans += MOD;
        cout << ans << '\n';
    }

    return 0;
}
