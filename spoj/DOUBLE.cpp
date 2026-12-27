#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int B;
        cin >> B;
        int mod = 2 * B - 1;
        int L = 0;
        int r = 0;
        long long pow_mod = 1;
        for (int len = 1; len <= 2 * mod + 5; ++len) {
            pow_mod = (pow_mod * B) % mod;
            int factor = (int)((pow_mod - 1 + mod) % mod);
            if (factor == 0) {
                r = 1;
                L = len;
                break;
            }
            int g = __gcd(factor, mod);
            int min_r = mod / g;
            if (min_r <= B - 1) {
                r = min_r;
                L = len;
                break;
            }
        }
        // Build base-B digits of r * (B^L - 1) little-endian
        vector<int> dig(L + 1, 0);
        dig[0] = B - r;
        for (int i = 1; i < L; ++i) dig[i] = B - 1;
        dig[L] = r - 1;
        // Long division by mod
        vector<int> q(L + 1, 0);
        int rem = 0;
        for (int i = L; i >= 0; --i) {
            rem = rem * B + dig[i];
            q[i] = rem / mod;
            rem %= mod;
        }
        // q[L] should be 0, remainder 0
        for (int i = L - 1; i >= 0; --i) {
            if (i < L - 1) cout << ' ';
            cout << q[i];
        }
        cout << '\n';
    }
    return 0;
}
