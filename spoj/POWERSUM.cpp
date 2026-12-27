#include <bits/stdc++.h>
using namespace std;

// MOD value
const int MOD = 1000000007;

// Fast exponentiation: computes (base^exp) % MOD
int mod_pow(int base, int exp, int mod) {
    int res = 1;
    while (exp > 0) {
        if (exp & 1) res = (1LL * res * base) % mod;
        base = (1LL * base * base) % mod;
        exp >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        int sum = 0;
        for (int i = 0; i < n; ++i) {
            int x;
            cin >> x;
            sum = (sum + x) % MOD;
        }
        int pow2 = mod_pow(2, n - 1, MOD);
        int ans = (1LL * sum * pow2) % MOD;
        cout << ans << '\n';
    }
    return 0;
}
