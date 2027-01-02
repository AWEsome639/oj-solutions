#include <iostream>
#include <vector>
using namespace std;

const long long MOD = 1000000007;
const int MAXS = 10000;

long long fact[MAXS + 1], invfact[MAXS + 1];

long long power(long long a, long long e, long long mod) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % mod;
        a = a * a % mod;
        e >>= 1;
    }
    return r;
}

void precompute() {
    fact[0] = 1;
    for (int i = 1; i <= MAXS; ++i) fact[i] = fact[i - 1] * i % MOD;
    invfact[MAXS] = power(fact[MAXS], MOD - 2, MOD);
    for (int i = MAXS; i >= 1; --i) invfact[i - 1] = invfact[i] * i % MOD;
}

long long C(int n, int k) {
    if (k < 0 || k > n) return 0;
    return fact[n] * invfact[k] % MOD * invfact[n - k] % MOD;
}

int main() {
    precompute();
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    int caseNo = 0;
    while (cin >> n) {
        vector<int> a(n);
        int total = 0;
        for (int i = 0; i < n; ++i) {
            cin >> a[i];
            total += a[i];
        }
        vector<long long> dp(total + 1, 0);
        dp[0] = 1;
        int cur = 0;
        for (int i = 0; i < n; ++i) {
            vector<long long> ndp(total + 1, 0);
            int c = a[i];
            for (int j = 0; j <= cur; ++j) {
                if (dp[j] == 0) continue;
                for (int k = 0; k <= c; ++k) {
                    ndp[j + k] = (ndp[j + k] + dp[j] * C(j + k, k)) % MOD;
                }
            }
            dp.swap(ndp);
            cur += c;
        }
        long long ans = 0;
        for (int j = 1; j <= cur; ++j) ans = (ans + dp[j]) % MOD;
        ++caseNo;
        cout << "Case " << caseNo << ": " << ans << "\n";
    }
    return 0;
}
