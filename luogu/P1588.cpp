// [USACO07OPEN] Catch That Cow S：BFS，每次可 p+1 / p-1 / 2p
// 上界取 2*max(x,y) 足够（越过 2y 再回来必不优）
#include <cstdio>
#include <cstring>
static int dist[200005], q[200005];
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        int x, y;
        scanf("%d %d", &x, &y);
        if (x >= y) { printf("%d\n", x - y); continue; }
        int lim = 2 * y + 5;
        for (int i = 0; i <= lim; ++i) dist[i] = -1;
        int h = 0, tl = 0;
        q[tl++] = x; dist[x] = 0;
        while (h < tl) {
            int u = q[h++];
            if (u == y) break;
            int nx[3] = {u + 1, u - 1, u * 2};
            for (int k = 0; k < 3; ++k) {
                int v = nx[k];
                if (v < 0 || v > lim || dist[v] != -1) continue;
                dist[v] = dist[u] + 1;
                q[tl++] = v;
            }
        }
        printf("%d\n", dist[y]);
    }
    return 0;
}
