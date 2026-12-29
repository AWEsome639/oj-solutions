#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<bool> comp(n + 1, false);
    vector<int> primes;
    for (int i = 2; i <= n; i++) {
        if (!comp[i]) {
            primes.push_back(i);
            if (1LL * i * i <= n)
                for (int j = i * i; j <= n; j += i) comp[j] = true;
        }
    }
    vector<long long> dp(n + 1, 0), ndp(n + 1, 0);
    dp[0] = 1;
    for (int p : primes) {
        ndp = dp;
        for (long long q = p; q <= n; ) {
            for (int s = 0; s + q <= n; s++) {
                if (dp[s]) ndp[s + (int)q] += dp[s];
            }
            if (q > n / p) break;
            q *= p;
        }
        dp.swap(ndp);
    }
    long long ans = 0;
    for (int s = 0; s <= n; s++) ans += dp[s];
    cout << ans << "\n";
    return 0;
}
