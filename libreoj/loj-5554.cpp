#include <cstdio>
#include <algorithm>
using namespace std;
const int N = 8005;
int t, n, m0;
int p[N], dep[N], siz[N];
int head[N], nxt[N];
int fcur[N], gcur_a[N], gcur_b[N], hcur[N], mx[N];
int fa[N], dd[N];
int bhead[N], bnxt[N];
static int ancT[805][N];

int main() {
    freopen("tree.in", "r", stdin);
    freopen("tree.out", "w", stdout);
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        scanf("%d %d", &n, &m0);
        for (int i = 2; i <= n; ++i) scanf("%d", &p[i]);
        dep[1] = 0;
        for (int i = 2; i <= n; ++i) dep[i] = dep[p[i]] + 1;
        for (int i = 1; i <= n; ++i) head[i] = -1;
        for (int i = n; i >= 2; --i) { nxt[i] = head[p[i]]; head[p[i]] = i; }
        for (int i = 1; i <= n; ++i) siz[i] = 1;
        for (int i = n; i >= 2; --i) siz[p[i]] += siz[i];
        int M = m0 + 1;
        int *gnext = gcur_a, *gcur = gcur_b;
        for (int i = 1; i <= n; ++i) { gnext[i] = 0; ancT[0][i] = i; }
        for (int d = 1; d <= M - 1; ++d) {
            for (int i = 1; i <= n; ++i)
                ancT[d][i] = (dep[i] >= d) ? p[ancT[d - 1][i]] : 0;
        }
        int ans = 0;
        for (int j = M; j >= 1; --j) {
            int d = j - 1;
            const int *anc = ancT[d];
            for (int i = 1; i <= n; ++i) { bhead[i] = -1; hcur[i] = 0; mx[i] = -1000000000; }
            for (int i = 1; i <= n; ++i) if (dep[i] >= d) {
                int x = anc[i];
                bnxt[i] = bhead[x]; bhead[x] = i;
            }
            for (int x = n; x >= 1; --x) {
                fa[x] = x; dd[x] = 0;
                int base = j * siz[x];
                int g = base;
                if (mx[x] > -500000000) { int cand = mx[x] + hcur[x] + j; if (cand > g) g = cand; }
                gcur[x] = g;
                fcur[x] = base;
                for (int c = head[x]; c != -1; c = nxt[c]) { fa[c] = x; dd[c] = hcur[x] - fcur[c]; }
                int best = fcur[x];
                for (int u = bhead[x]; u != -1; u = bnxt[u]) {
                    int r = u, s = 0;
                    while (fa[r] != r) { s += dd[r]; r = fa[r]; }
                    int cur = u, tot = s;
                    while (fa[cur] != cur) { int y = fa[cur]; int dy = dd[cur]; fa[cur] = r; dd[cur] = tot; tot -= dy; cur = y; }
                    int cand = j * (j - 1) + gcur[u] + s;
                    if (cand > best) best = cand;
                }
                fcur[x] = best;
                if (x > 1) {
                    int pp = p[x];
                    hcur[pp] += fcur[x];
                    int v = gnext[x] - fcur[x];
                    if (v > mx[pp]) mx[pp] = v;
                }
            }
            if (j == 1) ans = gcur[1];
            int *tmp = gnext; gnext = gcur; gcur = tmp;
        }
        printf("%d\n", ans);
    }
    return 0;
}
