#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<int> eu(m), ev(m);
    for (int i = 0; i < m; ++i) {
        scanf("%d %d", &eu[i], &ev[i]);
        eu[i]--; ev[i]--;
    }
    if (n <= 1) { printf("0.000000\n"); return 0; }
    double Cbin[50][50];
    memset(Cbin, 0, sizeof(Cbin));
    for (int i = 0; i <= m; ++i) {
        Cbin[i][0] = Cbin[i][i] = 1.0;
        for (int j = 1; j < i; ++j) Cbin[i][j] = Cbin[i - 1][j - 1] + Cbin[i - 1][j];
    }
    int FULL = 1 << n;
    vector<int> edgeCnt(FULL, 0);
    for (int S = 0; S < FULL; ++S) {
        int c = 0;
        for (int e = 0; e < m; ++e) {
            if (((S >> eu[e]) & 1) && ((S >> ev[e]) & 1)) c++;
        }
        edgeCnt[S] = c;
    }
    vector<vector<double>> conn(FULL, vector<double>(m + 1, 0.0));
    for (int S = 1; S < FULL; ++S) {
        int eS = edgeCnt[S];
        int root = S & (-S);
        if ((S & (S - 1)) == 0) {
            conn[S][0] = 1.0;
            continue;
        }
        for (int k = 0; k <= eS; ++k) conn[S][k] = Cbin[eS][k];
        int rest = S ^ root;
        // Enumerate proper subsets T of S containing root: T = root | sub, sub subset rest, sub != rest
        for (int sub = (rest - 1) & rest; ; sub = (sub - 1) & rest) {
            int T = root | sub;
            int U = S ^ T;
            int eT = edgeCnt[T], eU = edgeCnt[U];
            for (int i = 0; i <= eT; ++i) {
                double ct = conn[T][i];
                if (ct == 0.0) continue;
                for (int j = 0; j <= eU; ++j) {
                    conn[S][i + j] -= ct * Cbin[eU][j];
                }
            }
            if (sub == 0) break;
        }
    }
    double prob = 0.0;
    for (int k = 0; k <= m; ++k) {
        prob += conn[FULL - 1][k] / ((double)(m + 1) * Cbin[m][k]);
    }
    double ans = 1.0 - prob;
    if (ans < 0 && ans > -1e-9) ans = 0;
    printf("%.6f\n", ans);
    return 0;
}
