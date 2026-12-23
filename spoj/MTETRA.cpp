#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
static inline u64 mulmod(u64 a, u64 b, u64 mod) { return (u64)((__uint128_t)a * b % mod); }
static u64 powmod(u64 a, u64 e, u64 mod) {
    if (mod == 1) return 0;
    u64 r = 1 % mod;
    a %= mod;
    while (e) { if (e & 1) r = mulmod(r, a, mod); a = mulmod(a, a, mod); e >>= 1; }
    return r;
}
vector<int> primes;
void initPrimes() {
    const int LIM = 65540;
    vector<bool> comp(LIM + 1, false);
    for (int i = 2; i <= LIM; ++i) {
        if (!comp[i]) {
            primes.push_back(i);
            if (1LL * i * i <= LIM)
                for (long long j = 1LL * i * i; j <= LIM; j += i) comp[(int)j] = true;
        }
    }
}
u64 phiOf(u64 n) {
    u64 res = n, x = n;
    for (int p : primes) {
        if (1ULL * p * p > x) break;
        if (x % p == 0) {
            res -= res / p;
            while (x % p == 0) x /= p;
        }
    }
    if (x > 1) res -= res / x;
    return res;
}
// returns min(X^^N, cap); cap <= 64 typically or maybe arbitrary <=4e9
u64 capTower(u64 X, u64 N, u64 cap) {
    if (cap == 0) return 0;
    if (N == 0) return 1 >= cap ? cap : 1;
    if (X == 0) {
        u64 v = (N & 1ULL) ? 0ULL : 1ULL;
        return v >= cap ? cap : v;
    }
    if (X == 1) return 1 >= cap ? cap : 1;
    if (N == 1) return X >= cap ? cap : X;
    // Need X^E capped at cap, E = X^^(N-1) >=1 for X>=2
    if (X >= cap) return cap;
    // find smallest e with X^e >= cap
    u64 need = 0, prod = 1;
    while (prod < cap) {
        if (prod > (cap - 1) / X) { prod = cap; }
        else prod *= X;
        ++need;
    }
    // need <= 32 since X>=2, cap<=4.3e9
    u64 e = capTower(X, N - 1, need);
    if (e >= need) return cap;
    u64 res = 1;
    for (u64 i = 0; i < e; ++i) {
        if (res > (cap - 1) / X) return cap;
        res *= X;
    }
    return res >= cap ? cap : res;
}
pair<u64, bool> towerMod(u64 X, u64 N, u64 M) {
    if (X == 0) {
        u64 v = (N == 0) ? 1ULL : ((N & 1ULL) ? 0ULL : 1ULL);
        if (M == 1) return {0, v >= 1ULL};
        return {v % M, v >= M};
    }
    if (M == 1) return {0, true};
    if (N == 0) return {1 % M, 1 >= M};
    if (X == 1) return {1 % M, 1 >= M};
    if (N == 1) return {X % M, X >= M};
    u64 ph = phiOf(M);
    auto child = towerMod(X, N - 1, ph);
    u64 eMod = child.first;
    bool eGePh = child.second;
    u64 expUsed = eMod + (eGePh ? ph : 0);
    u64 val = powmod(X, expUsed, M);
    bool geM = (capTower(X, N, M) >= M);
    return {val, geM};
}
int main() {
    initPrimes();
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    out.reserve((size_t)T * 12);
    while (T--) {
        u64 X, N, M;
        scanf("%llu %llu %llu", &X, &N, &M);
        auto res = towerMod(X, N, M);
        out += to_string(res.first);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
