#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

long long modpow(long long a, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int MAXN = 80;
    vector<long long> fact(MAXN + 1), invfact(MAXN + 1);
    fact[0] = 1;
    for (int i = 1; i <= MAXN; ++i) fact[i] = fact[i - 1] * i % MOD;
    invfact[MAXN] = modpow(fact[MAXN], MOD - 2);
    for (int i = MAXN; i >= 1; --i) invfact[i - 1] = invfact[i] * i % MOD;

    auto C = [&](int n, int r) -> long long {
        if (r < 0 || r > n) return 0;
        return fact[n] * invfact[r] % MOD * invfact[n - r] % MOD;
    };

    for (int tc = 0; tc < 10; ++tc) {
        int k;
        cin >> k;
        vector<int> c(k);
        int n = 0;
        for (int i = 0; i < k; ++i) {
            cin >> c[i];
            n += c[i];
        }

        vector<long long> dp(n + 1, 0);
        dp[0] = 1;
        int curMax = 0;

        for (int i = 0; i < k; ++i) {
            int ci = c[i];
            vector<long long> ndp(n + 1, 0);
            for (int tot = 0; tot <= curMax; ++tot) {
                if (dp[tot] == 0) continue;
                for (int b = 1; b <= ci; ++b) {
                    long long ways = C(ci - 1, b - 1);
                    long long sign = ((ci - b) % 2 == 0) ? 1 : MOD - 1;
                    long long add = dp[tot] * ways % MOD * sign % MOD * invfact[b] % MOD;
                    ndp[tot + b] = (ndp[tot + b] + add) % MOD;
                }
            }
            dp.swap(ndp);
            curMax += ci;
        }

        long long ans = 0;
        for (int B = 0; B <= n; ++B) {
            ans = (ans + dp[B] * fact[B]) % MOD;
        }
        cout << ans << "\n";
    }

    return 0;
}
