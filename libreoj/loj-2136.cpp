#include <bits/stdc++.h>
using namespace std;
int popc(int x){int c=0;while(x){c+=x&1;x>>=1;}return c;}
int n, m;
int edgeU[50], edgeV[50];
int crossCount(int T, int S) {
    int cnt = 0;
    for (int e = 0; e < m; e++) {
        int u = edgeU[e], v = edgeV[e];
        if (!((S >> u) & 1) || !((S >> v) & 1)) continue;
        int ut = (T >> u) & 1, vt = (T >> v) & 1;
        if (ut != vt) cnt++;
    }
    return cnt;
}
double Cbin[50][50];
int main() {
    scanf("%d %d", &n, &m);
    for (int i = 0; i < m; i++) {
        scanf("%d %d", &edgeU[i], &edgeV[i]);
        edgeU[i]--; edgeV[i]--;
    }
    if (n == 1) { printf("0.000000\n"); return 0; }
    for (int i = 0; i <= m; i++) {
        Cbin[i][0] = Cbin[i][i] = 1;
        for (int j = 1; j < i; j++) Cbin[i][j] = Cbin[i-1][j-1] + Cbin[i-1][j];
    }
    int full = (1 << n) - 1;
    vector<vector<double>> C(1 << n, vector<double>(m + 1, 0.0));
    for (int S = 1; S <= full; S++) {
        if (popc(S) == 1) { C[S][0] = 1.0; continue; }
        vector<double> cur(m + 1, 0.0);
        cur[0] = 1.0;
        int rest = S & ~1;
        for (int T = rest; ; T = (T - 1) & rest) {
            int Tmask = T | 1;
            if (Tmask != S) {
                int c = crossCount(Tmask, S);
                vector<double> f(m + 1, 0.0);
                for (int j = 0; j <= c; j++) {
                    double sign = (j % 2 == 0) ? 1.0 : -1.0;
                    f[j] = sign * Cbin[c][j];
                }
                for (int a = 0; a <= m; a++) {
                    if (C[Tmask][a] == 0) continue;
                    for (int b = 0; b <= c && a + b <= m; b++)
                        cur[a + b] -= C[Tmask][a] * f[b];
                }
            }
            if (T == 0) break;
        }
        C[S] = cur;
    }
    double ans = 1.0;
    for (int k = 0; k <= m; k++) ans -= C[full][k] / (k + 1);
    printf("%.6f\n", ans);
    return 0;
}
// Time: O(3^n * m^2), Memory: O(2^n * m)
