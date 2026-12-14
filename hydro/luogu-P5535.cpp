#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

static ull mul_mod(ull a, ull b, ull mod) {
    ull res = 0;
    a %= mod;
    while (b > 0) {
        if (b & 1ULL) {
            res += a;
            if (res >= mod) res -= mod;
        }
        a += a;
        if (a >= mod) a -= mod;
        b >>= 1;
    }
    return res;
}

static ull pow_mod(ull a, ull e, ull mod) {
    ull res = 1 % mod;
    while (e > 0) {
        if (e & 1ULL) {
            res = mul_mod(res, a, mod);
        }
        a = mul_mod(a, a, mod);
        e >>= 1;
    }
    return res;
}

static bool is_prime(ull n) {
    if (n < 2) return false;

    static const ull bases[] = {
        2ULL, 3ULL, 5ULL, 7ULL, 11ULL, 13ULL,
        17ULL, 19ULL, 23ULL, 29ULL, 31ULL, 37ULL
    };
    const int cnt = (int)(sizeof(bases) / sizeof(bases[0]));

    for (int i = 0; i < cnt; ++i) {
        if (n % bases[i] == 0) {
            return n == bases[i];
        }
    }

    ull d = n - 1;
    int s = 0;
    while ((d & 1ULL) == 0) {
        d >>= 1;
        ++s;
    }

    for (int i = 0; i < cnt; ++i) {
        ull a = bases[i];
        if (a >= n) continue;

        ull x = pow_mod(a, d, n);
        if (x == 1 || x == n - 1) continue;

        bool composite = true;
        for (int r = 1; r < s; ++r) {
            x = mul_mod(x, x, n);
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

    ull n, k;
    cin >> n >> k;

    ull x = k + 1;
    ull upper = n + 1;

    if (is_prime(x) && 2ULL * x > upper) {
        cout << 1 << '\n';
    } else {
        cout << 2 << '\n';
    }

    return 0;
}
