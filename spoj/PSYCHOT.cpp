#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
typedef __uint128_t u128;
static inline u64 mulmod(u64 a, u64 b, u64 mod) { return (u64)((u128)a * b % mod); }
static u64 powmod(u64 a, u64 e, u64 mod) {
    u64 r = 1 % mod;
    a %= mod;
    while (e) { if (e & 1) r = mulmod(r, a, mod); a = mulmod(a, a, mod); e >>= 1; }
    return r;
}
static bool isPrime(u64 n) {
    if (n < 2) return false;
    for (u64 p : {2ULL,3ULL,5ULL,7ULL,11ULL,13ULL,17ULL,19ULL,23ULL,29ULL,31ULL,37ULL}) {
        if (n % p == 0) return n == p;
    }
    u64 d = n - 1, s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    static const u64 bases[] = {2ULL,3ULL,5ULL,7ULL,11ULL,13ULL,17ULL};
    for (u64 a : bases) {
        if (a >= n) break;
        u64 x = powmod(a, d, n);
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
int main() {
    const int LIM = 46500;
    vector<bool> comp(LIM + 1, false);
    vector<int> primes;
    for (int i = 2; i <= LIM; ++i) {
        if (!comp[i]) {
            primes.push_back(i);
            if (1LL * i * i <= LIM)
                for (long long j = 1LL * i * i; j <= LIM; j += i) comp[(int)j] = true;
        }
    }
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    out.reserve((size_t)T * 17);
    while (T--) {
        u64 N;
        scanf("%llu", &N);
        if (N <= 1) { out += "Ordinary Number\n"; continue; }
        u64 x = N;
        int even = 0, odd = 0;
        for (int p : primes) {
            if ((u128)p * p * p > x) break;
            if (x % p == 0) {
                int c = 0;
                while (x % p == 0) { x /= p; ++c; }
                if (c % 2 == 0) ++even; else ++odd;
            }
        }
        if (x > 1) {
            if (isPrime(x)) ++odd;
            else {
                u64 r = (u64)sqrtl((long double)x);
                while ((u128)(r + 1) * (r + 1) <= x) ++r;
                while ((u128)r * r > x) --r;
                if ((u128)r * r == x) ++even;
                else odd += 2;
            }
        }
        out += (even > odd ? "Psycho Number\n" : "Ordinary Number\n");
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
