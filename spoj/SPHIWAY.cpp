#include <cstdio>
#include <cstring>
#include <vector>
using namespace std;
const long long INF = 1000000000000000000LL;
struct Edge { int to, nxt, cap; long long cost; };
static vector<int> head;
static Edge ES[800005];
int ecnt = 0;
void addArc(int u, int v, int cap, long long cost) {
    ES[ecnt].to = v; ES[ecnt].cap = cap; ES[ecnt].cost = cost; ES[ecnt].nxt = head[u]; head[u] = ecnt++;
    ES[ecnt].to = u; ES[ecnt].cap = 0; ES[ecnt].cost = -cost; ES[ecnt].nxt = head[v]; head[v] = ecnt++;
}
int main() {
    int N, M, S, T;
    if (scanf("%d %d %d %d", &N, &M, &S, &T) != 4) return 0;
    head.assign(N + 1, -1);
    for (int i = 0; i < M; i++) {
        int u, v; long long c; scanf("%d %d %lld", &u, &v, &c);
        addArc(u, v, 1, c);
        addArc(v, u, 1, c);
    }
    static long long dist[10005];
    static int pre[10005], preE[10005], inq[10005];
    static int que[2000000];
    long long total = 0;
    int flow = 0;
    while (flow < 2) {
        for (int i = 0; i <= N; i++) { dist[i] = INF; pre[i] = -1; inq[i] = 0; }
        int qh = 0, qt = 0;
        dist[S] = 0; que[qt++] = S; inq[S] = 1;
        while (qh < qt) {
            int u = que[qh++]; inq[u] = 0;
            for (int e = head[u]; e != -1; e = ES[e].nxt) {
                if (ES[e].cap <= 0) continue;
                int v = ES[e].to;
                long long nd = dist[u] + ES[e].cost;
                if (nd < dist[v]) {
                    dist[v] = nd; pre[v] = u; preE[v] = e;
                    if (!inq[v]) { inq[v] = 1; que[qt++] = v; }
                }
            }
        }
        if (dist[T] >= INF) break;
        int v = T;
        while (v != S) { int e = preE[v]; ES[e].cap--; ES[e ^ 1].cap++; v = pre[v]; }
        total += dist[T];
        flow++;
    }
    if (flow < 2) printf("-1\n"); else printf("%lld\n", total);
    return 0;
}
