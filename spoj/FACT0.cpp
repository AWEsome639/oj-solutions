#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long u64;
typedef unsigned __int128 u128;

static mt19937_64 rng(0x9e3779b97f4a7c15ULL);

static u64 gcd64(u64 a, u64 b) { while (b) { u64 t = a % b; a = b; b = t; } return a; }

static inline u64 mulmod(u64 a, u64 b, u64 m) {
    return (u64)((u128)a * b % m);
}

static u64 powmod(u64 a, u64 d, u64 m) {
    u64 r = 1 % m;
    a %= m;
    while (d) {
        if (d & 1) r = mulmod(r, a, m);
        a = mulmod(a, a, m);
        d >>= 1;
    }
    return r;
}

static bool isPrime(u64 n) {
    if (n < 2) return false;
    for (u64 p : {2ULL, 3ULL, 5ULL, 7ULL, 11ULL, 13ULL, 17ULL, 19ULL, 23ULL, 29ULL, 31ULL, 37ULL}) {
        if (n % p == 0) return n == p;
    }
    u64 d = n - 1;
    int s = 0;
    while (!(d & 1)) { d >>= 1; s++; }
    for (u64 a : {2ULL, 325ULL, 9375ULL, 28178ULL, 450775ULL, 9780504ULL, 1795265022ULL}) {
        if (a % n == 0) continue;
        u64 x = powmod(a % n, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int r = 1; r < s; r++) {
            x = mulmod(x, x, n);
            if (x == n - 1) { composite = false; break; }
        }
        if (composite) return false;
    }
    return true;
}

static u64 pollard(u64 n) {
    if (n % 2 == 0) return 2;
    if (n % 3 == 0) return 3;
    while (true) {
        u64 c = rng() % (n - 1) + 1;
        u64 x = rng() % (n - 2) + 2;
        u64 y = x, d = 1;
        auto f = [&](u64 v) { return (mulmod(v, v, n) + c) % n; };
        for (int iter = 0; d == 1 && iter < 1000000; iter++) {
            x = f(x);
            y = f(f(y));
            u64 diff = x > y ? x - y : y - x;
            d = gcd64(diff, n);
        }
        if (d > 1 && d < n) return d;
    }
}

static void factor(u64 n, vector<u64>& fac) {
    if (n == 1) return;
    if (isPrime(n)) { fac.push_back(n); return; }
    u64 d = pollard(n);
    factor(d, fac);
    factor(n / d, fac);
}

int main() {
    u64 n;
    while (scanf("%llu", &n) == 1 && n != 0) {
        if (n == 1) { printf("1\n"); continue; }
        vector<u64> fac;
        factor(n, fac);
        sort(fac.begin(), fac.end());
        bool first = true;
        for (size_t i = 0; i < fac.size(); ) {
            size_t j = i;
            while (j < fac.size() && fac[j] == fac[i]) j++;
            if (!first) putchar(' ');
            first = false;
            printf("%llu^%llu", fac[i], (u64)(j - i));
            i = j;
        }
        putchar('\n');
    }
    return 0;
}
