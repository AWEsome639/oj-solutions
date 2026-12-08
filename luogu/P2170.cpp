// luogu P2170 选学霸：并查集求连通块大小 -> bitset 背包取最接近 m 的可达人数（并列取小）
#include <cstdio>
#include <vector>
#include <bitset>
#include <cstdlib>

const int MAXN = 20005;
static std::bitset<MAXN> f;
static int fa[MAXN];

int find(int x) {
    while (fa[x] != x) {
        fa[x] = fa[fa[x]];
        x = fa[x];
    }
    return x;
}

int main() {
    int n, m, k;
    if (scanf("%d %d %d", &n, &m, &k) != 3) return 0;
    for (int i = 1; i <= n; ++i) fa[i] = i;
    for (int i = 0; i < k; ++i) {
        int a, b;
        if (scanf("%d %d", &a, &b) != 2) break;
        int ra = find(a), rb = find(b);
        if (ra != rb) fa[ra] = rb;
    }
    std::vector<int> sz(n + 1, 0);
    for (int i = 1; i <= n; ++i) ++sz[find(i)];
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
        if (sz[i] > 0) f |= (f << sz[i]);
    int best = 0, bestd = -1;
    for (int s = 0; s <= n; ++s) {
        if (!f[s]) continue;
        int d = abs(s - m);
        if (bestd < 0 || d < bestd) {
            bestd = d;
            best = s;
        }
    }
    printf("%d\n", best);
    return 0;
}
