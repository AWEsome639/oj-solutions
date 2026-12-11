/* Star Way To Heaven: MST over stars + both borders; answer is half the max edge on the border-to-border path */
#include <cstdio>
#include <cmath>

static const int MAXK = 6005;
static double px[MAXK], py[MAXK];
static double low[MAXK];       /* squared distance to the current tree */
static int from[MAXK];
static char used[MAXK];
static double mx[MAXK];        /* largest edge on the tree path from the root */
static int k;
static double m;

static double sq(int i, int j) {
    if (i >= k && j >= k) return m * m;      /* bottom border to top border */
    if (i < k && j < k) {
        double dx = px[i] - px[j], dy = py[i] - py[j];
        return dx * dx + dy * dy;
    }
    int s = (i < k ? i : j);                 /* the star */
    int b = (i < k ? j : i);                 /* border: k = bottom, k+1 = top */
    double dy = (b == k) ? py[s] : (m - py[s]);
    return dy * dy;
}

int main() {
    int nIgnored;
    if (scanf("%d %lf %d", &nIgnored, &m, &k) != 3) return 0;
    for (int i = 0; i < k; ++i) scanf("%lf %lf", &px[i], &py[i]);

    int V = k + 2, bottom = k, top = k + 1;
    for (int i = 0; i < V; ++i) { used[i] = 0; low[i] = 1e100; from[i] = -1; mx[i] = 0; }
    low[bottom] = 0;
    for (int step = 0; step < V; ++step) {
        int u = -1;
        for (int i = 0; i < V; ++i)
            if (!used[i] && (u < 0 || low[i] < low[u])) u = i;
        if (u < 0) break;
        used[u] = 1;
        if (u != bottom) {
            double w = sqrt(low[u]);
            double pre = (from[u] >= 0) ? mx[from[u]] : 0;
            mx[u] = (pre > w) ? pre : w;
        }
        if (u == top) break;
        for (int v = 0; v < V; ++v) {
            if (used[v]) continue;
            double d = sq(u, v);
            if (d < low[v]) { low[v] = d; from[v] = u; }
        }
    }
    printf("%.8f\n", mx[top] / 2.0);
    return 0;
}
