#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
typedef unsigned __int128 u128;
static u64 mulmod(u64 a, u64 b, u64 mod) { return (u128)a * b % mod; }
static u64 powmod(u64 a, u64 e, u64 mod) {
    u64 r = 1 % mod;
    a %= mod;
    while (e > 0) {
        if (e & 1) r = mulmod(r, a, mod);
        a = mulmod(a, a, mod);
        e >>= 1;
    }
    return r;
}
static bool isPrime(u64 n) {
    if (n < 2) return false;
    static const u64 small[] = {2,3,5,7,11,13,17,19,23,29,31,37};
    for (u64 p : small) {
        if (n % p == 0) return n == p;
    }
    u64 d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    static const u64 bases[] = {2ULL, 325ULL, 9375ULL, 28178ULL, 450775ULL, 9780504ULL, 1795265022ULL};
    for (u64 a : bases) {
        if (a % n == 0) continue;
        u64 x = powmod(a % n, d, n);
        bool ok = (x == 1 || x == n - 1);
        for (int r = 1; r < s && !ok; ++r) {
            x = mulmod(x, x, n);
            if (x == n - 1) ok = true;
        }
        if (!ok) return false;
    }
    return true;
}
static bool isPOP(u64 n) {
    if (!isPrime(n)) return false;
    char buf[32];
    int L = snprintf(buf, sizeof(buf), "%llu", n);
    vector<int> dp(L + 1, -1);
    dp[0] = 0;
    for (int i = 0; i < L; ++i) {
        if (dp[i] < 0) continue;
        if (buf[i] == '0') continue;
        u64 val = 0;
        for (int j = i; j < L; ++j) {
            val = val * 10 + (u64)(buf[j] - '0');
            if (isPrime(val)) {
                dp[j + 1] = max(dp[j + 1], dp[i] + 1);
            }
        }
    }
    return dp[L] >= 2;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    vector<pair<u64,int>> qs;
    qs.reserve(T);
    for (int i = 0; i < T; ++i) {
        u64 m;
        scanf("%llu", &m);
        qs.push_back({m, i});
    }
    sort(qs.begin(), qs.end());
    vector<u64> ans(T);
    int qi = 0;
    while (qi < T) {
        u64 x = qs[qi].first;
        if (x < 2) x = 2;
        while (!isPOP(x)) ++x;
        while (qi < T && qs[qi].first <= x) {
            ans[qs[qi].second] = x;
            ++qi;
        }
    }
    string out;
    out.reserve(T * 12);
    for (int i = 0; i < T; ++i) {
        out += to_string(ans[i]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
