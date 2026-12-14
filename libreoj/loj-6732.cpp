#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<long long> s(k);
    long long prod = 1;
    for (int i = 0; i < k; i++) {
        cin >> s[i];
        prod = prod * (s[i] % MOD) % MOD;
    }
    if (k == 1) {
        cout << 1 << "\n";
        return 0;
    }
    vector<long long> h(k, 0);
    h[0] = 1;
    for (int i = 0; i < k; i++) {
        vector<long long> nh(k, 0);
        long long powS = 1;
        for (int c = 0; c < k; c++) {
            long long coef = (c + 1) * powS % MOD;
            for (int j = c; j < k; j++) {
                nh[j] = (nh[j] + h[j - c] * coef) % MOD;
            }
            powS = powS * (s[i] % MOD) % MOD;
        }
        h.swap(nh);
    }
    long long fact = 1;
    for (int i = 2; i <= k - 2; i++) fact = fact * i % MOD;
    long long ans = fact * prod % MOD * h[k - 2] % MOD;
    cout << ans << "\n";
    return 0;
}
// Time: O(k^2), Memory: O(k)
