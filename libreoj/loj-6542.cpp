#include <bits/stdc++.h>
using namespace std;

long long mulmod(long long a, long long b, long long p) {
    return (long long)((__int128)a * b % p);
}

long long powmod(long long a, long long e, long long p) {
    long long r = 1 % p;
    a %= p;
    while (e > 0) {
        if (e & 1) r = mulmod(r, a, p);
        a = mulmod(a, a, p);
        e >>= 1;
    }
    return r;
}

long long bsgs(long long a, long long b, long long p) {
    a %= p; b %= p;
    if (b == 1) return 0;
    long long q = p - 1;
    long long m = (long long)ceil(sqrtl((long double)q));

    unordered_map<long long, long long> baby;
    long long cur = 1 % p;
    for (long long j = 0; j < m; j++) {
        if (!baby.count(cur)) baby[cur] = j;
        cur = mulmod(cur, a, p);
    }
    long long am = powmod(a, m, p);
    long long invam = powmod(am, p - 2, p);
    long long giant = b;
    for (long long i = 0; i <= m; i++) {
        auto it = baby.find(giant);
        if (it != baby.end()) {
            long long x = i * m + it->second;
            if (x >= 0 && x < q) return x;
        }
        giant = mulmod(giant, invam, p);
    }
    return -1;
}

int main() {
    int T;
    long long p;
    scanf("%d %lld", &T, &p);
    while (T--) {
        long long a, b;
        scanf("%lld %lld", &a, &b);
        printf("%lld\n", bsgs(a, b, p));
    }
    return 0;
}
// Time: O(T sqrt(p) expected), Memory: O(sqrt(p))
