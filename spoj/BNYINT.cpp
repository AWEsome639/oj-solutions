#include <bits/stdc++.h>
using namespace std;

const int MOD = 10007;
int fact[MOD], invfact[MOD];

long long mod_pow(long long a, long long e) {
    long long r = 1;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int C(int n, int k) {
    if (n < 0 || k < 0 || k > n) return 0;
    return (long long)fact[n] * invfact[k] % MOD * invfact[n - k] % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    fact[0] = 1;
    for (int i = 1; i < MOD; ++i) {
        fact[i] = (long long)fact[i - 1] * i % MOD;
    }

    invfact[MOD - 1] = mod_pow(fact[MOD - 1], MOD - 2);
    for (int i = MOD - 2; i >= 0; --i) {
        invfact[i] = (long long)invfact[i + 1] * (i + 1) % MOD;
    }

    int N, K;
    int caseNo = 1;

    while (cin >> N >> K) {
        if (N == 0 && K == 0) break;

        string S, T;
        cin >> S >> T;

        int d = 0;
        for (int i = 0; i < N; ++i) {
            if (S[i] != T[i]) ++d;
        }

        long long answer = 0;

        for (int w = 0; w <= N; ++w) {
            int c0 = C(N - w, 3);
            int c1 = w * C(N - w, 2);
            int c2 = C(w, 2) * (N - w);
            int c3 = C(w, 3);

            int A = c0 + c2;
            int B = c1 + c3;

            long long coef = 0;
            for (int i = 0; i <= K; ++i) {
                long long term = (long long)C(A, i) * C(B, K - i) % MOD;
                if ((K - i) & 1) {
                    coef -= term;
                    if (coef < 0) coef += MOD;
                } else {
                    coef += term;
                    if (coef >= MOD) coef -= MOD;
                }
            }

            long long kraw = 0;
            for (int j = 0; j <= w; ++j) {
                long long term = (long long)C(d, j) * C(N - d, w - j) % MOD;
                if (j & 1) {
                    kraw -= term;
                    if (kraw < 0) kraw += MOD;
                } else {
                    kraw += term;
                    if (kraw >= MOD) kraw -= MOD;
                }
            }

            answer = (answer + kraw * coef) % MOD;
        }

        long long inv2 = mod_pow(2, MOD - 2);
        answer = answer * mod_pow(inv2, N) % MOD;

        cout << "Case #" << caseNo++ << ": " << answer << "\n";
    }

    return 0;
}
