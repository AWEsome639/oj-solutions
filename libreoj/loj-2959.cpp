#include <bits/stdc++.h>
using namespace std;

static const int INF = 1000000000;
int n, m, mm;
int a[15];
int Lm[200], Rm[200], Orig[200];
int distt[15][15];
int depthLim;
int pathBuf[200], bestPath[200], bestLen;

static inline int heuristic() {
    int k = 0;
    for (int i = 1; i <= n; i++) k += distt[i][a[i]];
    return k;
}

bool dfs(int dep, int pre) {
    int k = heuristic();
    if (k == 0) {
        bestLen = dep;
        for (int i = 0; i < dep; i++) bestPath[i] = pathBuf[i];
        return true;
    }
    // each swap decreases sum of token distances by at most 2
    if (2 * dep + k > 2 * depthLim) return false;
    for (int idx = 0; idx < mm; idx++) {
        if (idx == pre) continue;
        int x = Lm[idx], y = Rm[idx];
        swap(a[x], a[y]);
        pathBuf[dep] = Orig[idx];
        if (dfs(dep + 1, idx)) return true;
        swap(a[x], a[y]);
    }
    return false;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            distt[i][j] = (i == j ? 0 : INF);
    mm = 0;
    for (int i = 1; i <= m; i++) {
        int l, r;
        scanf("%d %d", &l, &r);
        if (l == r) continue; // no-op move, never useful in a shortest solution
        Lm[mm] = l; Rm[mm] = r; Orig[mm] = i; mm++;
        if (distt[l][r] > 1) distt[l][r] = distt[r][l] = 1;
    }
    for (int k = 1; k <= n; k++)
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++)
                if (distt[i][k] + distt[k][j] < distt[i][j])
                    distt[i][j] = distt[i][k] + distt[k][j];
    for (int i = 1; i <= n; i++) {
        if (distt[i][a[i]] >= INF / 2) {
            puts("NEMA");
            return 0;
        }
    }
    depthLim = 0;
    while (!dfs(0, -1)) depthLim++;
    printf("%d\n", bestLen);
    for (int i = 0; i < bestLen; i++) printf("%d\n", bestPath[i]);
    return 0;
}
