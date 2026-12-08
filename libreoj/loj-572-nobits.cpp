// LOJ 572 「LibreOJ Round #11」Misaka Network 与求和
// 求 Σ_{i,j<=N} f(gcd(i,j))^k mod 2^32，f(x)=x 的（带重数）次大质因子，f(1)=0, f(p)=1。
// 按 gcd=d 分组：#{(i,j):gcd=d} = 2*Φ(N/d)-1，Φ(m)=Σ_{i<=m}φ(i)。
// 故 答案 = Σ_{d=1}^{N} f(d)^k * (2Φ(N/d)-1)。
// 本实现用筛法求 f 与 φ：O(N) 时间 / O(N) 内存，仅适用于 N ≤ 1e7（约可拿 35 分）。
// N 到 2e9 需要洲阁筛/杜教筛求 f^k 的前缀和，本文件未实现。
#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <set>
#include <queue>
#include <iostream>
using namespace std;
typedef unsigned int u32;
typedef unsigned long long u64;

int main() {
    long long N, k;
    if (scanf("%lld %lld", &N, &k) != 2) return 0;
    const int CAP = 10000000;
    int LIM = (int)min<long long>(N, CAP);

    vector<int> spf(LIM + 1, 0), primes;
    primes.reserve(LIM / 10);
    for (int i = 2; i <= LIM; i++) {
        if (spf[i] == 0) { spf[i] = i; primes.push_back(i); }
        for (int p : primes) {
            if ((long long)p * i > LIM) break;
            spf[p * i] = p;
            if (p == spf[i]) break;
        }
    }
    // f[x] = 带重数次大质因子（合数）= max(spf[x], f[x/spf[x]])；质数取 1
    vector<int> f(LIM + 1, 0);
    for (int x = 2; x <= LIM; x++) {
        int p = spf[x], y = x / p;
        f[x] = (y == 1) ? 1 : max(p, f[y]);
    }
    // φ 与前缀 Φ
    vector<long long> Phi(LIM + 1, 0);
    if (LIM >= 1) {
        vector<int> phi(LIM + 1, 1);
        phi[1] = 1;
        for (int x = 2; x <= LIM; x++) {
            int p = spf[x], y = x / p;
            phi[x] = (spf[y] == p) ? phi[y] * p : phi[y] * (p - 1);
        }
        long long s = 0;
        for (int x = 1; x <= LIM; x++) { s += phi[x]; Phi[x] = s; }
    }
    u32 ans = 0;
    for (int d = 1; d <= LIM; d++) {
        if (f[d] == 0) continue;                 // d=1 -> 0^k = 0
        u32 base = (u32)f[d], res = 1, e = (u32)(k & 0xffffffffu);
        u64 be = (u64)k;
        while (be) {
            if (be & 1) res = (u32)((u64)res * base);
            base = (u32)((u64)base * base);
            be >>= 1;
        }
        long long cnt = 2 * Phi[LIM / d] - 1;    // 若 N>LIM 该项不精确
        ans = (u32)(ans + (u32)((u64)res * (u32)(cnt & 0xffffffffu)));
    }
    printf("%u\n", ans);
    return 0;
}
