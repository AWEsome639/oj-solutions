// LOJ #10066 「一本通 3.1 练习 1」新的开始
// 建虚拟源点 0：边 0->i 权 v_i（在第 i 口矿井自建发电站），边 i->j 权 p_ij（建电网）。
// 任一可行方案 <-> 增广图上的一棵生成树（与源点相连的边 = 该矿井自建电站，
// 同一连通块多个电站时删掉多余电站边不劣），故答案 = 增广图 (n+1 点) 的 MST。
// 完全图，Prim O(n^2)，n <= 300。全部开销用 long long：上界 300*1e5 = 3e7。
#include <cstdio>
#include <vector>
#include <algorithm>

typedef long long ll;

int main() {
    int n = 0;
    if (std::scanf("%d", &n) != 1) return 0;
    if (n <= 0) { std::printf("0\n"); return 0; }

    const int N = n + 1;                        // 0 = 虚拟源点，1..n = 矿井
    std::vector<ll> v(n + 1, 0);
    for (int i = 1; i <= n; ++i)
        if (std::scanf("%lld", &v[i]) != 1) return 0;

    std::vector<std::vector<ll> > p(n + 1, std::vector<ll>(n + 1, 0));
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            if (std::scanf("%lld", &p[i][j]) != 1) return 0;

    const ll INF = (ll)1e18;                    // 显式初值，不用非零哨兵 + memset
    std::vector<char> used(N, 0);
    std::vector<ll> best(N, INF);
    best[0] = 0;                                // 从虚拟源点起 Prim

    ll ans = 0;
    for (int it = 0; it < N; ++it) {
        int u = -1;
        for (int i = 0; i < N; ++i)
            if (!used[i] && (u < 0 || best[i] < best[u])) u = i;
        used[u] = 1;
        ans += best[u];
        for (int w = 1; w < N; ++w) {           // w = 0 首轮即入树，之后无需再松弛
            if (used[w] || w == u) continue;
            ll c = (u == 0) ? v[w] : p[u][w];    // w >= 1：u 为源点取电站价，否则取电网价
            if (c < best[w]) best[w] = c;
        }
    }
    std::printf("%lld\n", ans);
    return 0;
}
