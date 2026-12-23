#include <bits/stdc++.h>
using namespace std;
static const int MOD = 1000000009;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    vector<pair<int,int>> qs(T);
    int maxN = 0;
    for (int i = 0; i < T; ++i) {
        int N, K;
        scanf("%d %d", &N, &K);
        qs[i] = {N, K};
        if (N > maxN) maxN = N;
    }
    long long comb[27][27] = {0};
    for (int i = 0; i <= 26; ++i) {
        comb[i][0] = comb[i][i] = 1;
        for (int j = 1; j < i; ++j) comb[i][j] = comb[i-1][j-1] + comb[i-1][j];
    }
    vector<array<int,27>> u(maxN + 1), pw(maxN + 1);
    for (int q = 0; q <= 26; ++q) {
        pw[0][q] = 1 % MOD;
        for (int n = 1; n <= maxN; ++n) pw[n][q] = (long long)pw[n-1][q] * q % MOD;
        if (maxN >= 1) u[1][q] = q % MOD;
        for (int n = 2; n <= maxN; ++n) {
            long long val = (long long)q * u[n-1][q] % MOD;
            if ((n & 1) == 0) val -= u[n/2][q];
            val %= MOD; if (val < 0) val += MOD;
            u[n][q] = (int)val;
        }
    }
    string out;
    out.reserve((size_t)T * 12);
    for (auto &qu : qs) {
        int N = qu.first, K = qu.second;
        long long sum = 0;
        for (int j = 0; j <= K; ++j) {
            long long diff = pw[N][j] - u[N][j];
            if (diff < 0) diff += MOD;
            long long term = comb[K][j] % MOD * diff % MOD;
            if ((K - j) & 1) { sum -= term; if (sum < 0) sum += MOD; }
            else { sum += term; if (sum >= MOD) sum -= MOD; }
        }
        long long ans = comb[26][K] % MOD * sum % MOD;
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
