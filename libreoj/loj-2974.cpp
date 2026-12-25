#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k, a;
    if (scanf("%d %d %d", &n, &k, &a) != 3) return 0;
    // upper bound for k-th prime (k <= 5*10^5, p_k < 7.4*10^6)
    int LIM;
    if (k < 6) LIM = 15;
    else LIM = (int)(k * (log((double)k) + log(log((double)k))) + 100);
    vector<bool> comp(LIM + 1, false);
    vector<int> primes;
    primes.reserve(k);
    for (int i = 2; i <= LIM && (int)primes.size() < k; i++) {
        if (!comp[i]) {
            primes.push_back(i);
            if ((long long)i * i <= LIM)
                for (long long j = 1LL * i * i; j <= LIM; j += i) comp[(int)j] = true;
        }
    }
    long long m = n - 1;
    // Forward: track final seat of person a (initially seat a-1).
    long long pos = a - 1;
    for (int idx = 0; idx < k; idx++) {
        long long p = primes[idx];
        long long q = p % n, s = p % m;
        if (pos == 0) pos = q;
        else {
            long long t = pos - 1;
            pos = (q + 1 + (((t - s) % m + m) % m)) % n;
        }
    }
    long long R = (pos + 1) % n;
    long long L = (pos - 1 + n) % n;
    // Backward: find which initial people sit at those final seats.
    for (int idx = k - 1; idx >= 0; idx--) {
        long long p = primes[idx];
        long long q = p % n, s = p % m;
        auto prevSeat = [&](long long y) -> long long {
            if (y == q) return 0;
            long long off = (y - q - 1 + n) % n;
            return ((s + off) % m) + 1;
        };
        R = prevSeat(R);
        L = prevSeat(L);
    }
    printf("%lld %lld\n", R + 1, L + 1);
    return 0;
}
