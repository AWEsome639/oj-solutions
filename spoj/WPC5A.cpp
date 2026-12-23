#include <bits/stdc++.h>
using namespace std;
int main() {
    const int LIM = 1000000;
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
        long long n;
        scanf("%lld", &n);
        long long x = n;
        long long tau = 1;
        for (int p : primes) {
            if (1LL * p * p > x) break;
            if (x % p == 0) {
                int e = 0;
                while (x % p == 0) { x /= p; ++e; }
                tau *= (2LL * e + 1);
            }
        }
        if (x > 1) tau *= 3;
        printf("%lld\n", (tau - 1) / 2);
    }
    return 0;
}
