// bzoj-P1641 [Usaco2007 Nov] Cow Hurdles (ID 1191)
// Directed graph, query the path whose maximum edge height is minimized.
// Floyd variant: d[i][j] = min over paths of max edge weight on the path.
// d[i][j] = min(d[i][j], max(d[i][k], d[k][j])).
#include <cstdio>
#include <algorithm>
using namespace std;

const int INF = 1000000000;

int main() {
    int N, M, T;
    if (scanf("%d %d %d", &N, &M, &T) != 3) return 0;

    static int d[305][305];
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= N; j++) d[i][j] = (i == j) ? 0 : INF;
    }
    for (int k = 0; k < M; k++) {
        int S, E, H;
        scanf("%d %d %d", &S, &E, &H);
        if (H < d[S][E]) d[S][E] = H;
    }

    for (int k = 1; k <= N; k++) {
        for (int i = 1; i <= N; i++) {
            if (d[i][k] == INF) continue;
            for (int j = 1; j <= N; j++) {
                if (d[k][j] == INF) continue;
                int cand = max(d[i][k], d[k][j]);
                if (cand < d[i][j]) d[i][j] = cand;
            }
        }
    }

    for (int q = 0; q < T; q++) {
        int A, B;
        scanf("%d %d", &A, &B);
        if (d[A][B] == INF) printf("-1\n");
        else printf("%d\n", d[A][B]);
    }
    return 0;
}
