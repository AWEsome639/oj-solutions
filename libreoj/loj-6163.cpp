#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;

static char dp[51][51][51][51];
static char A[64], B[64];

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        scanf("%s %s", A, B);
        int n = (int)strlen(A), m = (int)strlen(B);
        memset(dp, 0, sizeof(dp));
        int ans = 0;
        for (int total = 0; total <= n + m; ++total) {
            int la0 = max(0, total - m), la1 = min(n, total);
            for (int la = la0; la <= la1; ++la) {
                int lb = total - la;
                for (int i = 0; i + la <= n; ++i) {
                    int j = i + la - 1;
                    for (int k = 0; k + lb <= m; ++k) {
                        int l = k + lb - 1;
                        bool ok = false;
                        if (total <= 1) {
                            ok = true;
                        } else {
                            if (la >= 2 && A[i] == A[j] && dp[i + 1][j][k][l + 1]) ok = true;
                            if (!ok && lb >= 2 && B[k] == B[l] && dp[i][j + 1][k + 1][l]) ok = true;
                            if (!ok && la >= 1 && lb >= 1 && A[i] == B[l] && dp[i + 1][j + 1][k][l]) ok = true;
                            if (!ok && la >= 1 && lb >= 1 && A[j] == B[k] && dp[i][j][k + 1][l + 1]) ok = true;
                        }
                        dp[i][j + 1][k][l + 1] = ok ? 1 : 0;
                        if (ok && total > ans) ans = total;
                    }
                }
            }
        }
        printf("%d\n", ans);
    }
    return 0;
}
