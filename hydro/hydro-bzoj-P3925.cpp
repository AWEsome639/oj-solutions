#include <bits/stdc++.h>
using namespace std;

int n, m;
int eu[64], ev[64];
int ecnt[1 << 10];
long long Cbin[64][64];
long long conn[1 << 10][64];

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < m; i++) {
        int a, b;
        if (scanf("%d %d", &a, &b) != 2) return 0;
        eu[i] = a - 1;
        ev[i] = b - 1;
    }
    if (n <= 1) {
        printf("0.000000\n");
        return 0;
    }
    int full = (1 << n) - 1;
    for (int i = 0; i <= m; i++) {
        Cbin[i][0] = 1;
        for (int j = 1; j <= i; j++)
            Cbin[i][j] = Cbin[i - 1][j - 1] + Cbin[i - 1][j];
    }
    for (int S = 0; S <= full; S++) {
        int c = 0;
        for (int i = 0; i < m; i++)
            if (((S >> eu[i]) & 1) && ((S >> ev[i]) & 1)) c++;
        ecnt[S] = c;
    }
    conn[1][0] = 1;
    for (int S = 1; S <= full; S++) {
        if (!(S & 1)) continue;
        int eS = ecnt[S];
        for (int k = 0; k <= eS; k++) conn[S][k] = Cbin[eS][k];
        int rest = S ^ 1;
        for (int sub = rest;; sub = (sub - 1) & rest) {
            int T = sub | 1;
            if (T != S) {
                int R = S ^ T;
                int eT = ecnt[T], eR = ecnt[R];
                for (int j = 0; j <= eT; j++) {
                    long long cj = conn[T][j];
                    if (cj == 0) continue;
                    for (int k = 0; k <= eR; k++)
                        conn[S][j + k] -= cj * Cbin[eR][k];
                }
            }
            if (sub == 0) break;
        }
    }
    long double ans = 0.0L;
    for (int k = 0; k <= m; k++) {
        long long d = Cbin[m][k] - conn[full][k];
        ans += (long double)d / ((long double)(m + 1) * (long double)Cbin[m][k]);
    }
    printf("%.6Lf\n", ans);
    return 0;
}
