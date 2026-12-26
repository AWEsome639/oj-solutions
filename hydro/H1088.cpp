#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long u64;
typedef __uint128_t u128;
static mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

static u64 mul_mod(u64 a, u64 b, u64 mod) { return (u64)((u128)a * b % mod); }
static u64 pow_mod(u64 a, u64 e, u64 mod) {
    u64 r = 1;
    while (e) {
        if (e & 1) r = mul_mod(r, a, mod);
        a = mul_mod(a, a, mod);
        e >>= 1;
    }
    return r;
}
static bool isPrime(u64 n) {
    if (n < 2) return false;
    static const u64 smallP[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (int i = 0; i < 12; i++) {
        if (n % smallP[i] == 0) return n == smallP[i];
    }
    u64 d = n - 1; int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    static const u64 bases[] = {2, 3, 5, 7, 11, 13};
    for (int bi = 0; bi < 6; bi++) {
        u64 a = bases[bi];
        if (a >= n) continue;
        u64 x = pow_mod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; r++) {
            x = mul_mod(x, x, n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}
static u64 gcd64(u64 a, u64 b) { while (b) { u64 t = a % b; a = b; b = t; } return a; }
static u64 pollard(u64 n) {
    if (n % 2 == 0) return 2;
    if (n % 3 == 0) return 3;
    while (true) {
        u64 c = rng() % (n - 2) + 1;
        u64 x = rng() % (n - 2) + 2;
        u64 y = x, d = 1;
        auto f = [&](u64 v) { return (mul_mod(v, v, n) + c) % n; };
        for (int iter = 0; d == 1 && iter < 1000000; iter++) {
            x = f(x); y = f(f(y));
            u64 diff = x > y ? x - y : y - x;
            d = gcd64(diff, n);
        }
        if (d > 1 && d < n) return d;
    }
}

static void factorRec(u64 n, vector<u64>& fs) {
    if (n == 1) return;
    if (isPrime(n)) { fs.push_back(n); return; }
    u64 d = pollard(n);
    factorRec(d, fs);
    factorRec(n / d, fs);
}
static u64 tauOf(u64 n) {
    if (n == 1) return 1;
    vector<u64> fs;
    factorRec(n, fs);
    sort(fs.begin(), fs.end());
    u64 res = 1;
    for (size_t i = 0; i < fs.size();) {
        size_t j = i;
        while (j < fs.size() && fs[j] == fs[i]) j++;
        res *= (u64)(j - i + 1);
        i = j;
    }
    return res;
}

int main() {
    u64 N;
    if (scanf("%llu", &N) != 1) return 0;
    if (N == 1) { printf("1\n"); return 0; }
    vector<u64> nf;
    factorRec(N, nf);
    sort(nf.begin(), nf.end());
    vector<u64> divs;
    divs.push_back(1);
    for (size_t i = 0; i < nf.size();) {
        size_t j = i;
        while (j < nf.size() && nf[j] == nf[i]) j++;
        int e = (int)(j - i);
        size_t oldSize = divs.size();
        u64 pw = 1;
        for (int q = 1; q <= e; q++) {
            pw *= nf[i];
            for (size_t k = 0; k < oldSize; k++) divs.push_back(divs[k] * pw);
        }
        i = j;
    }
    u64 ans = 1;
    for (size_t i = 0; i < divs.size(); i++) {
        if (divs[i] > 1) ans += tauOf(divs[i] - 1);
    }
    printf("%llu\n", ans);
    return 0;
}
