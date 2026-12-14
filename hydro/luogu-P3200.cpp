#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long p;
    if (scanf("%d %lld", &n, &p) != 2) return 0;
    int N = 2 * n;

    /* smallest prime factor sieve */
    vector<int> spf(N + 1, 0);
    for (int i = 2; i <= N; ++i) {
        if (spf[i] == 0) {
            spf[i] = i;
            if ((long long)i * i <= N) {
                for (long long j = (long long)i * i; j <= N; j += i)
                    if (spf[j] == 0) spf[j] = i;
            }
        }
    }

    /* answer = (2n)! / (n! (n+1)!), collect exact prime exponents */
    vector<int> ex(N + 1, 0);
    for (int m = n + 1; m <= N; ++m) {
        int x = m;
        while (x > 1) {
            int q = spf[x];
            while (x % q == 0) { ++ex[q]; x /= q; }
        }
    }
    for (int m = 2; m <= n + 1; ++m) {
        int x = m;
        while (x > 1) {
            int q = spf[x];
            while (x % q == 0) { --ex[q]; x /= q; }
        }
    }

    long long ans = 1 % p;
    for (int i = 2; i <= N; ++i) {
        if (ex[i] <= 0) continue;
        long long base = i % p, e = ex[i], r = 1 % p;
        while (e > 0) {
            if (e & 1) r = r * base % p;
            base = base * base % p;
            e >>= 1;
        }
        ans = ans * r % p;
    }
    printf("%lld\n", ans);
    return 0;
}
