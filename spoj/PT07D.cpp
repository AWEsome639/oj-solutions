#include <bits/stdc++.h>
using namespace std;

using int64 = long long;

int64 mod_pow(int64 a, int64 e, int64 mod) {
    int64 r = 1 % mod;
    a %= mod;
    while (e > 0) {
        if (e & 1) r = (r * a) % mod;
        a = (a * a) % mod;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int k;
    int64 n;
    int p;

    while (cin >> k >> n >> p) {
        if (k == 1) {
            if (n == 1 || n == 2) {
                cout << (1 % p) << "\n";
            } else {
                cout << mod_pow(n % p, n - 2, p) << "\n";
            }
        } else if (k == 2) {
            // labeled rooted trees: n^(n-1) mod p (n>=1; n=1 -> 1)
            cout << mod_pow(n % p, n - 1, p) << "\n";
        } else { // k == 3 or k == 4
            int nn = (int)n;
            if (nn == 1) {
                cout << (1 % p) << "\n";
                continue;
            }
            vector<int64> a(nn + 1, 0), c(nn + 1, 0), inv(nn + 1, 0);
            a[1] = 1 % p;
            if (nn >= 2) inv[1] = 1;
            for (int i = 2; i <= nn - 1; ++i) {
                inv[i] = (p - (int64)(p / i) * inv[p % i] % p) % p;
            }
            for (int kk = 1; kk <= nn; kk += 1) {
                c[kk] = (c[kk] + a[1]) % p;
            }
            for (int m = 2; m <= nn; ++m) {
                int64 sum = 0;
                for (int kk = 1; kk <= m - 1; ++kk) {
                    sum += a[m - kk] * c[kk];
                }
                sum %= p;
                int64 am = sum * inv[m - 1] % p;
                a[m] = am;
                int64 add = (int64)m * am % p;
                for (int kk = m; kk <= nn; kk += m) {
                    c[kk] += add;
                    if (c[kk] >= p) c[kk] -= p;
                }
            }
            if (k == 3) {
                cout << a[nn] % p << "\n";
            } else {
                if (p == 2) {
                    // nn <= p = 2
                    cout << (1 % p) << "\n";
                    continue;
                }
                int64 S = 0;
                for (int i = 1; i <= nn - 1; ++i) {
                    S += a[i] * a[nn - i] % p;
                    if (S >= p) S -= p;
                }
                int64 extra = 0;
                if (nn % 2 == 0) extra = a[nn / 2];
                int64 val = (S - extra) % p;
                if (val < 0) val += p;
                int64 inv2 = (p - (int64)(p / 2) * inv[p % 2] % p) % p;
                int64 half = val * inv2 % p;
                int64 ans = (a[nn] - half) % p;
                if (ans < 0) ans += p;
                cout << ans << "\n";
            }
        }
    }
    return 0;
}
