/* NAIVELOK - Naive Loki */
#include <cstdio>
#include <cstring>

static const long long MOD = 1000000007LL;
static long long P[105][105];   /* palindromic index-subsets count, empty included */
static long long A[105][105];   /* subsets that use position i as first kept char */

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    char s[128];
    long long pw[128];
    pw[0] = 1;
    for (int i = 1; i < 128; i++) pw[i] = pw[i - 1] * 2 % MOD;
    while (T-- > 0) {
        if (scanf("%127s", s) != 1) break;
        int K = (int)strlen(s);
        for (int i = 0; i <= K; i++)
            for (int j = 0; j <= K; j++) {
                P[i][j] = (i > j) ? 1 : 0;
                A[i][j] = 0;
            }
        for (int i = K - 1; i >= 0; i--) {
            A[i][i] = 1;
            P[i][i] = (P[i + 1][i] + 1) % MOD;
            for (int j = i + 1; j < K; j++) {
                long long add = (s[i] == s[j]) ? P[i + 1][j - 1] : 0;
                A[i][j] = (A[i][j - 1] + add) % MOD;
                P[i][j] = (P[i + 1][j] + A[i][j]) % MOD;
            }
        }
        long long tot = pw[K];
        long long pal = P[0][K - 1];
        long long ans = ((tot - pal) % MOD + MOD) % MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
