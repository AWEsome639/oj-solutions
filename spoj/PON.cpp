#include <bits/stdc++.h>
using namespace std;

using ull = unsigned long long;
using u128 = __uint128_t;

ull mod_mul(ull a, ull b, ull mod) {
    return (ull)((u128)a * b % mod);
}

ull mod_pow(ull a, ull d, ull mod) {
    ull res = 1;
    a %= mod;
    while (d) {
        if (d & 1) res = mod_mul(res, a, mod);
        a = mod_mul(a, a, mod);
        d >>= 1;
    }
    return res;
}

bool is_prime(ull n) {
    if (n < 2) return false;
    static const ull small_primes[] = {2,3,5,7,11,13,17,19,23,29,31,37};
    for (ull p : small_primes) {
        if (n == p) return true;
        if (n % p == 0) return false;
    }
    ull d = n - 1;
    int s = 0;
    while ((d & 1) == 0) {
        d >>= 1;
        s++;
    }
    static const ull bases[] = {2ULL, 325ULL, 9375ULL, 28178ULL, 450775ULL, 9780504ULL, 1795265022ULL};
    for (ull a : bases) {
        if (a % n == 0) continue;
        ull x = mod_pow(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int r = 1; r < s; r++) {
            x = mod_mul(x, x, n);
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite) return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        ull n;
        cin >> n;
        cout << (is_prime(n) ? "YES" : "NO") << '\n';
    }
    return 0;
}
