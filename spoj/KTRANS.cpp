#include <cstdio>
#include <algorithm>
using namespace std;

struct Edge {
    int u, v;
    long long w, lim;
};

static const int MAXN = 55;
static const long long INF = 1LL << 60;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    static Edge es[2500];
    static long long ans[MAXN][MAXN], prev[MAXN], cur[MAXN];
    while (T--) {
        int N, M, K;
        scanf("%d %d %d", &N, &M, &K);
        for (int i = 0; i < M; ++i) {
            scanf("%d %d %lld %lld", &es[i].u, &es[i].v, &es[i].w, &es[i].lim);
        }
        for (int i = 1; i <= N; ++i)
            for (int j = 1; j <= N; ++j) ans[i][j] = INF;
        for (int s = 1; s <= N; ++s) {
            for (int v = 1; v <= N; ++v) prev[v] = INF;
            prev[s] = 0;
            ans[s][s] = 0;
            for (int step = 1; step <= K; ++step) {
                for (int v = 1; v <= N; ++v) cur[v] = INF;
                for (int i = 0; i < M; ++i) {
                    const Edge& e = es[i];
                    if (prev[e.u] != INF && prev[e.u] <= e.lim) {
                        long long nd = prev[e.u] + e.w;
                        if (nd < cur[e.v]) cur[e.v] = nd;
                    }
                }
                for (int v = 1; v <= N; ++v) {
                    prev[v] = cur[v];
                    if (prev[v] < ans[s][v]) ans[s][v] = prev[v];
                }
            }
        }
        for (int i = 1; i <= N; ++i) {
            for (int j = 1; j <= N; ++j) {
                if (j > 1) putchar(' ');
                if (ans[i][j] >= INF) printf("-1");
                else printf("%lld", ans[i][j]);
            }
            putchar('\n');
        }
    }
    return 0;
}
