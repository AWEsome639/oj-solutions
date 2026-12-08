// LOJ 2317 「NOIP2017」奶酪
// 并查集：把每个空洞看成点，额外加「下表面」「上表面」两个虚点。
// 两球心距离 <= 2r 即相切/相交 => 连通；球心 z <= r 与下表面连通，
// z + r >= h 与上表面连通。最后判上下表面是否同属一个集合。
// 距离用 __int128 比较平方（坐标到 1e9，差值平方和可能超 long long）。
// 复杂度 O(T n^2 alpha)。
#include <cstdio>
#include <vector>

static std::vector<int> par;

static int find(int x) {
    while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
    return x;
}

static void unite(int a, int b) {
    a = find(a); b = find(b);
    if (a != b) par[a] = b;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n, h, r;
        scanf("%d %d %d", &n, &h, &r);
        std::vector<long long> x(n), y(n), z(n);
        for (int i = 0; i < n; ++i) scanf("%lld %lld %lld", &x[i], &y[i], &z[i]);

        const int BOT = n, TOP = n + 1;   // 下表面 / 上表面
        par.assign(n + 2, 0);
        for (int i = 0; i < n + 2; ++i) par[i] = i;

        const long long rr = 2LL * r;
        const __int128 rr2 = (__int128)rr * rr;
        for (int i = 0; i < n; ++i) {
            if (z[i] <= r) unite(i, BOT);
            if (z[i] + r >= h) unite(i, TOP);
            for (int j = 0; j < i; ++j) {
                long long dx = x[i] - x[j], dy = y[i] - y[j], dz = z[i] - z[j];
                __int128 d2 = (__int128)dx * dx + (__int128)dy * dy + (__int128)dz * dz;
                if (d2 <= rr2) unite(i, j);
            }
        }
        puts(find(BOT) == find(TOP) ? "Yes" : "No");
    }
    return 0;
}
