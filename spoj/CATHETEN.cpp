#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
typedef unsigned __int128 u128;
static u64 modpow(u64 a, u64 e, u64 m) {
    u64 r = 1 % m; a %= m;
    while (e) { if (e & 1) r = (u64)((u128)r * a % m); a = (u64)((u128)a * a % m); e >>= 1; }
    return r;
}
static bool isPrime(u64 n) {
    if (n < 2) return false;
    for (u64 p : {2ULL,3ULL,5ULL,7ULL,11ULL,13ULL,17ULL,19ULL,23ULL,29ULL,31ULL,37ULL}) {
        if (n % p == 0) return n == p;
    }
    u64 d = n - 1; int s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    for (u64 a : {2ULL,3ULL,5ULL,7ULL,11ULL,13ULL,17ULL}) {
        if (a >= n) continue;
        u64 x = modpow(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; ++r) {
            x = (u64)((u128)x * x % n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}
static u64 mygcd(u64 a, u64 b) { while (b) { u64 t = a % b; a = b; b = t; } return a; }
static u64 pollard(u64 n) {
    if (n % 2 == 0) return 2;
    if (n % 3 == 0) return 3;
    for (u64 c = 1; ; ++c) {
        u64 x = 2, y = 2, d = 1;
        auto f = [&](u64 v) { return (u64)(((u128)v * v + c) % n); };
        while (d == 1) {
            x = f(x); y = f(f(y));
            u64 diff = x > y ? x - y : y - x;
            d = mygcd(diff, n);
        }
        if (d != n) return d;
    }
}
static void factor(u64 n, map<u64,int> &cnt) {
    if (n == 1) return;
    if (isPrime(n)) { cnt[n]++; return; }
    u64 d = pollard(n);
    factor(d, cnt); factor(n / d, cnt);
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out; out.reserve(T * 4);
    const int smallPrimes[] = {2,3,5,7,11,13,17,19,23,29,31,37};
    while (T--) {
        u64 n;
        scanf("%llu", &n);
        u64 m = (n % 2 == 0) ? n / 2 : n;
        if (m <= 1) { out += "0\n"; continue; }
        map<u64,int> cnt;
        u64 tmp = m;
        for (int p : smallPrimes) {
            while (tmp % (u64)p == 0) { cnt[(u64)p]++; tmp /= (u64)p; }
        }
        if (tmp > 1) factor(tmp, cnt);
        long long tau = 1;
        for (auto &kv : cnt) tau *= (2LL * kv.second + 1);
        out += to_string((tau - 1) / 2);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
