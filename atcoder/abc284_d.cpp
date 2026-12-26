#include <bits/stdc++.h>
using namespace std;

using u64 = unsigned long long;
using u128 = __uint128_t;

u64 mod_mul(u64 a, u64 b, u64 m) {
    return (u128)a * b % m;
}

u64 mod_pow(u64 a, u64 d, u64 m) {
    u64 r = 1;
    while (d) {
        if (d & 1) r = mod_mul(r, a, m);
        a = mod_mul(a, a, m);
        d >>= 1;
    }
    return r;
}

bool is_prime(u64 n) {
    if (n < 2) return false;
    static const u64 small[] = {2,3,5,7,11,13,17,19,23,29,31,37};
    for (u64 p : small) {
        if (n == p) return true;
        if (n % p == 0) return false;
    }
    u64 d = n - 1, s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    for (u64 a : small) {
        u64 x = mod_pow(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool ok = false;
        for (u64 i = 1; i < s; ++i) {
            x = mod_mul(x, x, n);
            if (x == n - 1) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}

u64 gcd_u64(u64 a, u64 b) {
    while (b) { u64 t = a % b; a = b; b = t; }
    return a;
}

u64 pollard_rho(u64 n) {
    if ((n & 1) == 0) return 2;
    static mt19937_64 rng(123456789);
    while (true) {
        u64 c = rng() % (n - 1) + 1;
        u64 x = rng() % n, y = x, d = 1;
        auto f = [&](u64 v) { return (mod_mul(v, v, n) + c) % n; };
        while (d == 1) {
            x = f(x);
            y = f(f(y));
            u64 diff = x > y ? x - y : y - x;
            d = gcd_u64(diff, n);
        }
        if (d != n) return d;
    }
}

void factor(u64 n, map<u64,int>& mp) {
    if (n == 1) return;
    if (is_prime(n)) { mp[n]++; return; }
    u64 d = pollard_rho(n);
    factor(d, mp);
    factor(n / d, mp);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        u64 N;
        cin >> N;
        map<u64,int> mp;
        factor(N, mp);
        u64 p = 0, q = 0;
        for (auto& pr : mp) {
            if (pr.second == 2) p = pr.first;
            else q = pr.first;
        }
        cout << p << " " << q << "\n";
    }
    return 0;
}
