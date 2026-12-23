#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
typedef __uint128_t u128;
u64 mulmod(u64 a, u64 b, u64 m) { return (u128)a * b % m; }
u64 powmod(u64 a, u64 e, u64 m) {
    u64 r = 1 % m;
    while (e) {
        if (e & 1) r = mulmod(r, a, m);
        a = mulmod(a, a, m);
        e >>= 1;
    }
    return r;
}
bool isPrime(u64 n) {
    if (n < 2) return false;
    static const u64 smallPrimes[] = {2,3,5,7,11,13,17,19,23,29,31,37};
    for (u64 p : smallPrimes) {
        if (n % p == 0) return n == p;
    }
    u64 d = n - 1, s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    // deterministic for < 2^64
    static const u64 bases[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
    for (u64 a : bases) {
        if (a % n == 0) continue;
        u64 x = powmod(a % n, d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (u64 r = 1; r < s; ++r) {
            x = mulmod(x, x, n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}
// returns a^e if <= limit, else limit+1
u64 powLimit(u64 a, int e, u64 limit) {
    u128 res = 1;
    for (int i = 0; i < e; ++i) {
        res *= a;
        if (res > limit) return limit + 1;
    }
    return (u64)res;
}
bool isPrimePower(u64 n);
bool isPrimePowerRec(u64 n, int depth) {
    if (n <= 1) return false;
    if (isPrime(n)) return true;
    static const int exps[] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59};
    for (int q : exps) {
        long double est = powl((long double)n, 1.0L / q);
        u64 r = (u64)(est + 0.5L);
        if (r < 2) r = 2;
        while (powLimit(r, q, n) < n) ++r;
        while (r > 1 && powLimit(r - 1, q, n) >= n) --r;
        if (powLimit(r, q, n) == n) return isPrimePowerRec(r, depth + 1);
    }
    return false;
}
bool isPrimePower(u64 n) { return isPrimePowerRec(n, 0); }
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        u64 n;
        cin >> n;
        if (n == 1) { cout << "0\n"; continue; }
        if (n == 2) { cout << "1\n"; continue; }
        if (n == 4) { cout << "3\n"; continue; }
        if ((n & 1ULL) == 0) {
            if (n % 4 == 0) { cout << "1\n"; continue; }
            u64 m = n / 2;
            if (isPrimePower(m)) cout << (n - 1) << '\n';
            else cout << "1\n";
        } else {
            if (isPrimePower(n)) cout << (n - 1) << '\n';
            else cout << "1\n";
        }
    }
    return 0;
}
