#include <bits/stdc++.h>
using namespace std;
static const int MOD = 1000000007;
static int Cc[205][205];
static int A[105][205];
int main() {
    for (int i = 0; i <= 200; ++i) {
        Cc[i][0] = Cc[i][i] = 1;
        for (int j = 1; j < i; ++j) {
            int v = Cc[i-1][j-1] + Cc[i-1][j];
            if (v >= MOD) v -= MOD;
            Cc[i][j] = v;
        }
    }
    A[0][0] = 1;
    for (int n = 1; n <= 100; ++n) {
        for (int t = 0; t <= 200; ++t) {
            long long s = 0;
            for (int k = 0; k <= t; k += 2) {
                long long term = 1LL * Cc[t][k] * Cc[k][k/2] % MOD * A[n-1][t-k] % MOD;
                s += term;
                if (s >= (long long)MOD * MOD) s %= MOD;
            }
            A[n][t] = (int)(s % MOD);
        }
    }
    int Q;
    if (scanf("%d", &Q) != 1) return 0;
    string out;
    out.reserve((size_t)Q * 11);
    while (Q--) {
        int N, T;
        scanf("%d %d", &N, &T);
        out += to_string(A[N][T]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
