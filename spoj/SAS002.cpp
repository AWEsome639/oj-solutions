#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
typedef __uint128_t u128;
static const u64 MOD = 1000000007ULL;
static inline u64 mul_mod(u64 a, u64 b, u64 mod) { return (u64)((u128)a * b % mod); }
static u64 pow_mod(u64 a, u64 e, u64 mod) {
    u64 r = 1 % mod;
    a %= mod;
    while (e) {
        if (e & 1) r = mul_mod(r, a, mod);
        a = mul_mod(a, a, mod);
        e >>= 1;
    }
    return r;
}
static u64 gcd_u64(u64 a, u64 b) { while (b) { u64 t = a % b; a = b; b = t; } return a; }
static const u64 smallPrimes[] = {2,3,5,7,11,13,17,19,23,29,31,37};
static bool isPrime(u64 n) {
    if (n < 2) return false;
    for (u64 p : smallPrimes) {
        if (n % p == 0) return n == p;
    }
    u64 d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    for (u64 a : smallPrimes) {
        if (a >= n) continue;
        u64 x = pow_mod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int r = 1; r < s; ++r) {
            x = mul_mod(x, x, n);
            if (x == n - 1) { composite = false; break; }
        }
        if (composite) return false;
    }
    return true;
}
static mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
static u64 pollard(u64 n) {
    if (n % 2 == 0) return 2;
    if (n % 3 == 0) return 3;
    while (true) {
        u64 c = rng() % (n - 1) + 1;
        u64 x = rng() % (n - 2) + 2;
        u64 y = x, d = 1;
        auto f = [&](u64 v) -> u64 { return (u64)(((u128)mul_mod(v, v, n) + c) % n); };
        while (d == 1) {
            x = f(x);
            y = f(f(y));
            u64 diff = x > y ? x - y : y - x;
            d = gcd_u64(diff, n);
        }
        if (d != n) return d;
    }
}
static void factor_rec(u64 n, map<u64, int> &fac) {
    if (n == 1) return;
    if (isPrime(n)) { fac[n]++; return; }
    u64 d = pollard(n);
    factor_rec(d, fac);
    factor_rec(n / d, fac);
}
static void factorize(u64 n, map<u64, int> &fac) {
    for (u64 p : smallPrimes) {
        while (n % p == 0) { fac[p]++; n /= p; }
    }
    if (n > 1) factor_rec(n, fac);
}
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    string out;
    while (t--) {
        u64 n;
        scanf("%llu", &n);
        if (n == 1) { out += "1\n"; continue; }
        map<u64, int> fac;
        factorize(n, fac);
        u64 dcount = 1;
        for (auto &kv : fac) dcount *= (u64)(kv.second + 1);
        u64 ans;
        if ((dcount & 1ULL) == 0) {
            ans = pow_mod(n % MOD, dcount / 2, MOD);
        } else {
            u64 root = 1;
            for (auto &kv : fac) {
                for (int j = 0; j < kv.second / 2; ++j) root *= kv.first;
            }
            ans = mul_mod(root % MOD, pow_mod(n % MOD, (dcount - 1) / 2, MOD), MOD);
        }
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
