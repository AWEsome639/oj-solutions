/* GS - Going to school
 * Expected number of edges walked on a tree random walk from st to en.
 * E[en] = 0; for u != en: E[u] = 1 + sum p(u,v) E[v].
 * Solve the resulting N x N linear system by Gauss-Jordan elimination.
 */
#include <cstdio>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;

static const double EPS = 1e-12;

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int N, st, en;
        scanf("%d %d %d", &N, &st, &en);
        vector<vector<int> > adj(N + 1);
        vector<vector<int> > wt(N + 1);
        vector<int> deg(N + 1, 0);
        for (int i = 0; i < N - 1; i++) {
            int u, v, c;
            scanf("%d %d %d", &u, &v, &c);
            adj[u].push_back(v);
            wt[u].push_back(c);
            adj[v].push_back(u);
            wt[v].push_back(c);
            deg[u] += c;
            deg[v] += c;
        }

        vector<vector<double> > a(N, vector<double>(N + 1, 0.0));
        for (int u = 1; u <= N; u++) {
            int row = u - 1;
            if (u == en) {
                a[row][u - 1] = 1.0;
                a[row][N] = 0.0;
                continue;
            }
            a[row][u - 1] = 1.0;
            for (size_t k = 0; k < adj[u].size(); k++) {
                int v = adj[u][k];
                double p = (double)wt[u][k] / deg[u];
                a[row][v - 1] -= p;
            }
            a[row][N] = 1.0;
        }

        for (int col = 0; col < N; col++) {
            int piv = col;
            for (int r = col + 1; r < N; r++) {
                if (fabs(a[r][col]) > fabs(a[piv][col])) piv = r;
            }
            swap(a[piv], a[col]);
            double div = a[col][col];
            if (fabs(div) < EPS) continue;
            for (int j = col; j <= N; j++) a[col][j] /= div;
            for (int r = 0; r < N; r++) {
                if (r == col) continue;
                double f = a[r][col];
                if (fabs(f) < EPS) continue;
                for (int j = col; j <= N; j++) a[r][j] -= f * a[col][j];
            }
        }

        printf("%.5f\n", a[st - 1][N]);
    }
    return 0;
}
