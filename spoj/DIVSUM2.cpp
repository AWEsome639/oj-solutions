#include <bits/stdc++.h>
using namespace std;

using u64 = unsigned long long;
using u128 = __uint128_t;

u64 mod_mul(u64 a, u64 b, u64 mod) {
    return (u128)a * b % mod;
}

u64 mod_pow(u64 a, u64 d, u64 mod) {
    u64 res = 1;
    while (d) {
        if (d & 1) res = mod_mul(res, a, mod);
        a = mod_mul(a, a, mod);
        d >>= 1;
    }
    return res;
}

bool is_prime(u64 n) {
    if (n < 2) return false;
    static const u64 small_primes[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (u64 p : small_primes) {
        if (n % p == 0) return n == p;
    }
    u64 d = n - 1;
    int s = 0;
    while ((d & 1) == 0) {
        d >>= 1;
        s++;
    }
    static const u64 bases[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
    for (u64 a : bases) {
        if (a % n == 0) continue;
        u64 x = mod_pow(a, d, n);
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

u64 pollard_rho(u64 n) {
    if (n % 2 == 0) return 2;
    if (n % 3 == 0) return 3;
    mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    while (true) {
        u64 c = rng() % (n - 1) + 1;
        u64 x = rng() % n;
        u64 y = x;
        u64 d = 1;
        auto f = [&](u64 v) -> u64 {
            return (mod_mul(v, v, n) + c) % n;
        };
        while (d == 1) {
            x = f(x);
            y = f(f(y));
            u64 diff = x > y ? x - y : y - x;
            d = __gcd(diff, n);
        }
        if (d != n) return d;
    }
}

void factor(u64 n, map<u64, int>& cnt) {
    if (n == 1) return;
    if (is_prime(n)) {
        cnt[n]++;
        return;
    }
    u64 d = pollard_rho(n);
    factor(d, cnt);
    factor(n / d, cnt);
}

string u128_to_string(u128 x) {
    if (x == 0) return "0";
    string s;
    while (x) {
        s.push_back('0' + (int)(x % 10));
        x /= 10;
    }
    reverse(s.begin(), s.end());
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        u64 n;
        cin >> n;
        if (n == 1) {
            cout << "0\n";
            continue;
        }
        map<u64, int> cnt;
        factor(n, cnt);
        u128 sigma = 1;
        for (auto& p : cnt) {
            u64 prime = p.first;
            int e = p.second;
            u128 term = 0;
            u128 pk = 1;
            for (int i = 0; i <= e; i++) {
                term += pk;
                pk *= prime;
            }
            sigma *= term;
        }
        u128 ans = sigma - n;
        cout << u128_to_string(ans) << '\n';
    }
    return 0;
}
