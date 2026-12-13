#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007;

int n, l;
vector<long long> fact, invfact;

long long power(long long a, long long b) {
    long long r = 1;
    a %= MOD;
    while (b) {
        if (b & 1) r = r * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return r;
}

long long C(int N, int K) {
    if (K < 0 || K > N) return 0;
    return fact[N] * invfact[K] % MOD * invfact[N - K] % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> l;
    vector<int> r(n);
    for (int i = 0; i < n; i++) cin >> r[i];
    sort(r.begin(), r.end());

    int maxF = l + n + 5;
    fact.resize(maxF);
    invfact.resize(maxF);
    fact[0] = 1;
    for (int i = 1; i < maxF; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[maxF - 1] = power(fact[maxF - 1], MOD - 2);
    for (int i = maxF - 2; i >= 0; i--) invfact[i] = invfact[i + 1] * (i + 1) % MOD;

    vector<vector<long long>> prev(n + 2, vector<long long>(l + 1, 0));
    prev[0][0] = 1;
    for (int i = 1; i <= n; i++) {
        vector<vector<long long>> cur(n + 2, vector<long long>(l + 1, 0));
        int ri = r[i - 1];
        for (int j = 0; j <= i; j++) {
            for (int d = 0; d <= l; d++) {
                long long v = 0;
                // new group
                if (j >= 1 && d >= 1) v += (long long)j * prev[j - 1][d - 1];
                // attach to an end
                if (d >= ri) v += (2LL * j) % MOD * prev[j][d - ri] % MOD;
                // merge two groups
                if (j + 1 <= i - 1 && d >= 2 * ri - 1) {
                    v += (long long)j * prev[j + 1][d - (2 * ri - 1)] % MOD;
                }
                cur[j][d] = ((v % MOD) + MOD) % MOD;
            }
        }
        prev.swap(cur);
    }
    long long ans = 0;
    for (int d = 0; d <= l; d++) {
        ans = (ans + prev[1][d] * C(l - d + n, n)) % MOD;
    }
    cout << ans << "\n";
    return 0;
}
// Time: O(n^2 * l), Memory: O(n * l)
