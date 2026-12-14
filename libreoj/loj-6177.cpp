#include <bits/stdc++.h>
using namespace std;

const long long INF = 1e18;
int n, m, q;
long long d[25][25];
int S[12], T[12];
long long L[12], R[12];
long long dp[1 << 10][12];

int main() {
    scanf("%d %d %d", &n, &m, &q);
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) d[i][j] = (i == j ? 0 : INF);
    for (int i = 0; i < m; i++) {
        int u, v; long long c;
        scanf("%d %d %lld", &u, &v, &c);
        d[u][v] = min(d[u][v], c);
    }
    for (int k = 1; k <= n; k++)
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++)
                if (d[i][k] < INF && d[k][j] < INF)
                    d[i][j] = min(d[i][j], d[i][k] + d[k][j]);

    for (int i = 0; i < q; i++) {
        scanf("%d %d %lld %lld", &S[i], &T[i], &L[i], &R[i]);
    }
    for (int mask = 0; mask < (1 << q); mask++)
        for (int i = 0; i < q; i++) dp[mask][i] = INF;

    for (int i = 0; i < q; i++) {
        long long arr = d[1][S[i]];
        long long finish = max(arr, L[i]) + d[S[i]][T[i]];
        if (finish <= R[i]) dp[1 << i][i] = finish;
    }

    int ans = 0;
    for (int mask = 1; mask < (1 << q); mask++) {
        for (int i = 0; i < q; i++) {
            if (!(mask & (1 << i)) || dp[mask][i] == INF) continue;
            int cnt = 0;
            for (int x = mask; x; x &= x - 1) cnt++;
            ans = max(ans, cnt);
            for (int j = 0; j < q; j++) {
                if (mask & (1 << j)) continue;
                long long arr = dp[mask][i] + d[T[i]][S[j]];
                long long finish = max(arr, L[j]) + d[S[j]][T[j]];
                if (finish <= R[j])
                    dp[mask | (1 << j)][j] = min(dp[mask | (1 << j)][j], finish);
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}
// Time: O(2^q * q^2 + n^3), Memory: O(2^q * q + n^2)
