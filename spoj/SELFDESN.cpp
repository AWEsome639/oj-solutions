#include <bits/stdc++.h>
using namespace std;

using int64 = long long;

int64 mod_pow(int64 base, int64 exp, int64 mod) {
    int64 res = 1 % mod;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) res = (res * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int64 n, m;
        cin >> n >> m;
        int64 ans;
        if (n == 1) {
            ans = 100 % m;
        } else if (n == 2) {
            ans = 136 % m;
        } else if (n == 3) {
            ans = 1425 % m;
        } else {
            int64 b = n + 3; // base
            int64 b_mod = b % m;
            // p = b^(b-3) mod m
            int64 p = mod_pow(b_mod, b - 3, m);
            // V = (b-4)*b^(b-1) + 2*b^(b-2) + b^(b-3) + b^3
            // = ((b-4)*b^2 + 2*b + 1) * b^(b-3) + b^3
            int64 term1 = ((b - 4) % m) * b_mod % m * b_mod % m;
            int64 term2 = (2 % m) * b_mod % m;
            int64 coeff = (term1 + term2 + 1) % m;
            int64 b3 = b_mod * b_mod % m * b_mod % m;
            ans = (coeff * p % m + b3) % m;
        }
        cout << ans << '\n';
    }
    return 0;
}
