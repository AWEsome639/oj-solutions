#include <bits/stdc++.h>
using namespace std;
int main() {
    const int LIM = 46340;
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
    while (T--) {
        unsigned int m, n;
        scanf("%u %u", &m, &n);
        map<unsigned int, pair<int,int>> fac;
        unsigned int x = m;
        for (int p : primes) {
            if (1ULL * p * p > x) break;
            if (x % p == 0) {
                int c = 0;
                while (x % p == 0) { x /= p; ++c; }
                fac[p].first = c;
            }
        }
        if (x > 1) fac[x].first++;
        x = n;
        for (int p : primes) {
            if (1ULL * p * p > x) break;
            if (x % p == 0) {
                int c = 0;
                while (x % p == 0) { x /= p; ++c; }
                fac[p].second = c;
            }
        }
        if (x > 1) fac[x].second++;
        unsigned long long ans = 1;
        for (auto &kv : fac) {
            int a = kv.second.first, b = kv.second.second;
            if (a == b) continue;
            int c = max(a, b);
            unsigned long long p = kv.first;
            while (c--) ans *= p;
        }
        printf("%llu\n", ans);
    }
    return 0;
}
