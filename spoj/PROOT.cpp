#include <bits/stdc++.h>
using namespace std;

using u64 = unsigned long long;
using u128 = __uint128_t;

u64 mod_pow(u64 a, u64 e, u64 mod) {
    u64 res = 1;
    a %= mod;
    while (e > 0) {
        if (e & 1) res = (u128)res * a % mod;
        a = (u128)a * a % mod;
        e >>= 1;
    }
    return res;
}

vector<u64> factor_distinct(u64 x) {
    vector<u64> fac;
    if (x % 2 == 0) {
        fac.push_back(2);
        while (x % 2 == 0) x /= 2;
    }
    for (u64 d = 3; d * d <= x; d += 2) {
        if (x % d == 0) {
            fac.push_back(d);
            while (x % d == 0) x /= d;
        }
    }
    if (x > 1) fac.push_back(x);
    return fac;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    u64 p;
    int n;
    while (cin >> p >> n) {
        if (p == 0 && n == 0) break;
        vector<u64> fac = factor_distinct(p - 1);
        for (int i = 0; i < n; ++i) {
            u64 r;
            cin >> r;
            bool ok = true;
            if (p == 2) {
                // p-1 = 1, no factors, r=1 is primitive root
                ok = (r == 1);
            } else {
                if (mod_pow(r, p - 1, p) != 1) {
                    ok = false;
                } else {
                    for (u64 q : fac) {
                        if (mod_pow(r, (p - 1) / q, p) == 1) {
                            ok = false;
                            break;
                        }
                    }
                }
            }
            cout << (ok ? "YES" : "NO") << '\n';
        }
    }
    return 0;
}
