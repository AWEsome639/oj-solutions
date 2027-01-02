// DCEPCA06 - Saving BOB
// Count N-digit numbers whose adjacent digits differ by at least K (mod 1e9+7).
// N up to 1e9, so the digit transition is a 10x10 matrix fast-power problem.
#include <cstdio>
#include <vector>
#include <cstdlib>
using namespace std;

static const long long MOD = 1000000007LL;
static const int SZ = 10;

typedef vector<vector<long long>> Matrix;

Matrix mul(const Matrix &a, const Matrix &b) {
    Matrix c(SZ, vector<long long>(SZ, 0));
    for (int i = 0; i < SZ; ++i)
        for (int k = 0; k < SZ; ++k) {
            if (a[i][k] == 0) continue;
            for (int j = 0; j < SZ; ++j)
                c[i][j] = (c[i][j] + a[i][k] * b[k][j]) % MOD;
        }
    return c;
}

Matrix matpow(Matrix base, long long e) {
    Matrix res(SZ, vector<long long>(SZ, 0));
    for (int i = 0; i < SZ; ++i) res[i][i] = 1;
    while (e > 0) {
        if (e & 1) res = mul(res, base);
        base = mul(base, base);
        e >>= 1;
    }
    return res;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        long long N;
        int K;
        scanf("%lld %d", &N, &K);

        Matrix Tm(SZ, vector<long long>(SZ, 0));
        for (int e = 0; e < SZ; ++e)
            for (int d = 0; d < SZ; ++d)
                if (abs(d - e) >= K) Tm[e][d] = 1;

        Matrix P = matpow(Tm, N - 1);

        // Initial vector: first digit 1..9 each appears once, digit 0 cannot lead.
        long long ans = 0;
        for (int e = 0; e < SZ; ++e) {
            long long sum = 0;
            for (int d = 1; d < SZ; ++d)
                sum = (sum + P[e][d]) % MOD;
            ans = (ans + sum) % MOD;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
