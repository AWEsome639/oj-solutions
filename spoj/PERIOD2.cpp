#include <bits/stdc++.h>
using namespace std;

int main() {
    const int MAXN = 10000000;
    vector<int> primes;
    vector<bool> comp(MAXN + 1, false);
    for (int i = 2; i <= MAXN; ++i) {
        if (!comp[i]) primes.push_back(i);
        for (int p : primes) {
            long long v = 1LL * i * p;
            if (v > MAXN) break;
            comp[(int)v] = true;
            if (i % p == 0) break;
        }
    }

    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int N;
        long long M;
        scanf("%d %lld", &N, &M);
        long long ans = 1 % M;
        for (int p : primes) {
            if (p > N) break;
            long long q = p;
            while (q * p <= N) q *= p;   // highest power p^a <= N
            ans = (ans * q) % M;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
