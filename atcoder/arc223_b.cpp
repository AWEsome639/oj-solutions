#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 998244353;
static const int MAXN = 200005;
long long fact_[MAXN], inv_fact_[MAXN];

long long pw(long long a, long long e) {
    long long r = 1;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

long long comb(int n, int k) {
    if (k < 0 || k > n) return 0;
    return fact_[n] * inv_fact_[k] % MOD * inv_fact_[n - k] % MOD;
}

int main() {
    fact_[0] = 1;
    for (int i = 1; i < MAXN; i++) fact_[i] = fact_[i - 1] * i % MOD;
    inv_fact_[MAXN - 1] = pw(fact_[MAXN - 1], MOD - 2);
    for (int i = MAXN - 1; i > 0; i--) inv_fact_[i - 1] = inv_fact_[i] * i % MOD;

    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int N; long long K;
        scanf("%d %lld", &N, &K);
        vector<long long> A(N);
        for (int i = 0; i < N; i++) scanf("%lld", &A[i]);
        vector<long long> cls(N);
        for (int i = 0; i < N; i++) {
            long long r = A[i] % K;
            long long o = (K - r) % K;
            cls[i] = min(r, o);
        }
        // group positions by class id
        vector<int> ord(N);
        for (int i = 0; i < N; i++) ord[i] = i;
        sort(ord.begin(), ord.end(), [&](int x, int y) {
            if (cls[x] != cls[y]) return cls[x] < cls[y];
            return x < y;
        });
        long long ans = 1 % MOD;
        int p = 0;
        while (p < N) {
            long long c = cls[ord[p]];
            bool self = (c == 0) || (2 * c == K);
            int q = p;
            while (q < N && cls[ord[q]] == c) q++;
            // split into consecutive-index runs
            int s = p;
            while (s < q) {
                int e = s + 1;
                while (e < q && ord[e] == ord[e - 1] + 1) e++;
                int len = e - s;
                if (self) {
                    ans = ans * fact_[len] % MOD;
                    // divide by multiplicities of equal values inside run
                    vector<long long> vals;
                    for (int i = s; i < e; i++) vals.push_back(A[ord[i]]);
                    sort(vals.begin(), vals.end());
                    int i = 0;
                    while (i < len) {
                        int j = i + 1;
                        while (j < len && vals[j] == vals[i]) j++;
                        ans = ans * inv_fact_[j - i] % MOD;
                        i = j;
                    }
                } else {
                    int cntLow = 0;
                    for (int i = s; i < e; i++)
                        if ((A[ord[i]] % K) == c) cntLow++;
                    ans = ans * comb(len, cntLow) % MOD;
                }
                s = e;
            }
            p = q;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
