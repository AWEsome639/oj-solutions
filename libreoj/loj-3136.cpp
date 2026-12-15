#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;

long long modpow(long long a, long long b) {
    long long r = 1;
    while (b) {
        if (b & 1) r = r * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return r;
}

int main() {
    int r, s, n;
    if (scanf("%d %d %d", &r, &s, &n) != 3) return 0;
    vector<int> a((size_t)r * s);
    for (int i = 0; i < r; ++i)
        for (int j = 0; j < s; ++j)
            scanf("%d", &a[(size_t)i * s + j]);

    if (n <= 1) {
        int N = r + s - 2, K = r - 1;
        vector<long long> fact(N + 1, 1);
        for (int i = 1; i <= N; ++i) fact[i] = fact[i - 1] * i % MOD;
        long long ans = fact[N] * modpow(fact[K], MOD - 2) % MOD * modpow(fact[N - K], MOD - 2) % MOD;
        printf("%lld\n", ans);
        return 0;
    }

    int w = n - 1;
    // state 0: product >= n (quotient k = 0)
    // state >=1: k = floor(w / product) > 0, product < n
    vector<int> vals; // vals[state]
    vals.push_back(0);
    vector<int> g(w + 1, 0);
    for (int i = 1; i <= w; ) {
        int q = w / i;
        vals.push_back(q);
        g[q] = (int)vals.size() - 1;
        i = w / q + 1;
    }
    int S = (int)vals.size();
    vector<int> transMap(S);
    for (int k = 0; k < S; ++k) transMap[k] = k; // placeholder unused

    vector<int> dp((size_t)s * S, 0), ndp(S);

    int firstVal = a[0];
    int q0 = (firstVal <= w) ? w / firstVal : 0;
    int st0 = (q0 == 0) ? 0 : g[q0];
    dp[st0] = 1;

    for (int i = 0; i < r; ++i) {
        for (int j = 0; j < s; ++j) {
            if (i == 0 && j == 0) continue;
            int av = a[(size_t)i * s + j];
            fill(ndp.begin(), ndp.end(), 0);
            int *topPtr = &dp[(size_t)j * S];
            int *leftPtr = (j > 0) ? &dp[(size_t)(j - 1) * S] : NULL;
            if (av == 1) {
                for (int k = 0; k < S; ++k) {
                    int sum = topPtr[k];
                    if (leftPtr && i > 0) { sum += leftPtr[k]; if (sum >= MOD) sum -= MOD; }
                    else if (leftPtr && i == 0) { sum += leftPtr[k]; if (sum >= MOD) sum -= MOD; }
                    ndp[k] = sum;
                }
            } else {
                for (int k = 0; k < S; ++k) {
                    int sum = topPtr[k];
                    if (leftPtr) { sum += leftPtr[k]; if (sum >= MOD) sum -= MOD; }
                    if (sum == 0) continue;
                    int q = vals[k];
                    int nq = (q == 0) ? 0 : q / av;
                    int nk = (nq == 0) ? 0 : g[nq];
                    int nv = ndp[nk] + sum;
                    if (nv >= MOD) nv -= MOD;
                    ndp[nk] = nv;
                }
            }
            memcpy(&dp[(size_t)j * S], &ndp[0], sizeof(int) * S);
        }
    }
    printf("%d\n", dp[(size_t)(s - 1) * S + 0]);
    return 0;
}
