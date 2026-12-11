#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;

static long long pw(long long b, long long e) {
    long long r = 1 % MOD;
    b %= MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> inv(N + 2, 0);
    inv[1] = 1;
    for (int i = 2; i <= N + 1; i++) inv[i] = (MOD - (MOD / i) * inv[MOD % i] % MOD) % MOD;

    vector<vector<long long> > dp(N + 1, vector<long long>(N + 1, 0));
    dp[0][0] = 1;
    for (int i = 1; i <= N; i++) {
        vector<vector<long long> > nd(N + 1, vector<long long>(N + 1, 0));
        long long cur = 1, f = 1;
        for (int x = 2; x <= i; x++) f = f * x % MOD;
        cur = pw(f, MOD - 2);
        for (int j = 0; j <= N; j++)
            for (int s = 0; s <= N; s++) {
                if (!dp[j][s]) continue;
                nd[j][s] = (nd[j][s] + dp[j][s]) % MOD;
                if (s + i <= N && j + 1 <= N)
                    nd[j + 1][s + i] = (nd[j + 1][s + i] + dp[j][s] * cur) % MOD;
            }
        dp = nd;
    }

    long long bad = 0;
    for (int j = 0; j <= N; j++) {
        for (int s = 0; s <= N; s++) {
            if (!dp[j][s]) continue;
            long long term = dp[j][s];
            long long fall = 1;
            for (int x = 0; x < s; x++) fall = fall * ((N - x) % MOD) % MOD;
            term = term * fall % MOD;
            term = term * pw(N - j, N - s) % MOD;
            if (j & 1) bad = (bad - term % MOD + MOD) % MOD;
            else bad = (bad + term) % MOD;
        }
    }
    long long total = pw(N, N);
    cout << (total - bad + MOD) % MOD << "\n";
    return 0;
}
