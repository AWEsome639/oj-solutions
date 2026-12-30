#include <cstdio>
const int MOD = 1000003;
const int N = 1000000;
static int D[N + 1];
static int invt[N + 1];
int main() {
    invt[1] = 1;
    for (int i = 2; i <= N; i++) invt[i] = (int)((long long)(MOD - MOD / i) * invt[MOD % i] % MOD);
    D[0] = 1; D[1] = 3;
    for (int m = 2; m <= N; m++) {
        long long v = (3LL * (2LL * m - 1) % MOD) * D[m - 1] % MOD;
        v = (v - (long long)(m - 1) * D[m - 2] % MOD) % MOD;
        if (v < 0) v += MOD;
        D[m] = (int)(v * invt[m] % MOD);
    }
    int T; if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n; scanf("%d", &n);
        printf("%d\n", D[n - 1]);
    }
    return 0;
}
