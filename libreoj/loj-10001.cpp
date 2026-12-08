// LOJ 10001 「一本通 1.1 例 2」种树
// 贪心：按区间右端点升序，区间内不足 t 棵就从右往左补（右边位置能覆盖更多后续区间）。
// 用 Fenwick 数已种棵数 + 并查集跳过已种位置，总复杂度 O(h log n + n*alpha)。
#include <cstdio>
#include <algorithm>
using namespace std;

struct Seg { int b, e, t; };
static bool cmp(const Seg &x, const Seg &y) { return x.e < y.e; }

static int n, h;
static Seg s[5005];
static int bit[30005];
static int par[30005];

static void add(int i, int v) { for (; i <= n; i += i & -i) bit[i] += v; }
static int qsum(int i) { int r = 0; for (; i > 0; i -= i & -i) r += bit[i]; return r; }
static int find(int x) {
    if (x <= 0) return 0;
    int r = x;
    while (par[r] != r) r = par[r];
    while (par[x] != r) { int nx = par[x]; par[x] = r; x = nx; }
    return r;
}

int main() {
    if (scanf("%d %d", &n, &h) != 2) return 0;
    for (int i = 0; i < h; i++) scanf("%d %d %d", &s[i].b, &s[i].e, &s[i].t);
    sort(s, s + h, cmp);
    for (int i = 0; i <= n + 1; i++) par[i] = i;
    int ans = 0;
    for (int i = 0; i < h; i++) {
        int b = s[i].b, e = s[i].e, t = s[i].t;
        int cur = qsum(e) - qsum(b - 1);
        while (cur < t) {
            int p = find(e);
            if (p < b) break;
            add(p, 1);
            par[p] = find(p - 1);
            cur++; ans++;
        }
    }
    printf("%d\n", ans);
    return 0;
}
