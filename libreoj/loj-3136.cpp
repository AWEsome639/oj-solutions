#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

long long fact[605], invFact[605];

long long power(long long a, long long b) {
    long long r = 1;
    while (b) {
        if (b & 1) r = r * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return r;
}

long long C(int x, int y) {
    if (y < 0 || y > x) return 0;
    return fact[x] * invFact[y] % MOD * invFact[x - y] % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int r, s, n;
    cin >> r >> s >> n;
    vector<vector<int> > a(r + 1, vector<int>(s + 1));
    for (int i = 1; i <= r; ++i)
        for (int j = 1; j <= s; ++j)
            cin >> a[i][j];
    fact[0] = 1;
    for (int i = 1; i <= 600; ++i) fact[i] = fact[i - 1] * i % MOD;
    invFact[600] = power(fact[600], MOD - 2);
    for (int i = 599; i >= 0; --i) invFact[i] = invFact[i + 1] * (i + 1) % MOD;

    vector<unordered_map<int, long long> > dp(s + 1);
    for (int i = 1; i <= r; ++i) {
        for (int j = 1; j <= s; ++j) {
            unordered_map<int, long long> cur;
            long long av = a[i][j];
            if (i == 1 && j == 1) {
                if (av < n) cur[(int)av] = 1;
            } else {
                for (unordered_map<int, long long>::iterator it = dp[j].begin(); it != dp[j].end(); ++it) {
                    long long np = (long long)it->first * av;
                    if (np < n) cur[(int)np] = (cur[(int)np] + it->second) % MOD;
                }
                if (j > 1) {
                    for (unordered_map<int, long long>::iterator it = dp[j - 1].begin(); it != dp[j - 1].end(); ++it) {
                        long long np = (long long)it->first * av;
                        if (np < n) cur[(int)np] = (cur[(int)np] + it->second) % MOD;
                    }
                }
            }
            dp[j] = move(cur);
        }
    }
    long long less = 0;
    for (unordered_map<int, long long>::iterator it = dp[s].begin(); it != dp[s].end(); ++it)
        less = (less + it->second) % MOD;
    long long total = C(r + s - 2, r - 1);
    long long ans = (total - less % MOD + MOD) % MOD;
    cout << ans << "\n";
    return 0;
}
// Time: O(r * s * K), Memory: O(s * K)
