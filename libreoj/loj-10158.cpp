#include <bits/stdc++.h>
using namespace std;
int n, d[35], rt[35][35];
long long dp[35][35];
void dfs(int l, int r) {
    if (l > r) return;
    int k = rt[l][r];
    printf("%d ", k);
    dfs(l, k - 1);
    dfs(k + 1, r);
}
int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) scanf("%d", &d[i]);
    for (int i = 1; i <= n; i++) { dp[i][i] = d[i]; rt[i][i] = i; }
    for (int len = 2; len <= n; len++)
        for (int l = 1; l + len - 1 <= n; l++) {
            int r = l + len - 1;
            long long best = -1; int bk = l;
            for (int k = l; k <= r; k++) {
                long long L = (k == l ? 1 : dp[l][k - 1]);
                long long R = (k == r ? 1 : dp[k + 1][r]);
                long long v = L * R + d[k];
                if (v > best) { best = v; bk = k; }
            }
            dp[l][r] = best; rt[l][r] = bk;
        }
    printf("%lld\n", dp[1][n]);
    dfs(1, n);
    printf("\n");
    return 0;
}
