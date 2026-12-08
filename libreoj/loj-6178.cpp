// loj-6178 「美团 CodeM 初赛 Round B」景区路线规划
// 题意：n 个点 m 条边的无向图。点 i 玩一次耗 c_i 分钟，两人开心度 +h1_i,+h2_i。
//       总共 k 分钟。先等概率选一个点作为起点并玩掉它；之后每玩完一个项目，
//       等概率选择"当前可达、且走过去+玩项目仍来得及"的邻居继续；没有则提前结束。
//       分别求两人最终开心度的期望（保留 5 位小数）。
// 做法：f[u][t] = 此刻位于 u、还剩 t 分钟（u 尚未玩）时，之后获得的期望开心度。
//       f[u][t] = h_u + [若 t-c_u 之后存在 v 使 t-c_u >= t_{uv}+c_v，
//                 则为这些 v 的 f[v][t-c_u-t_{uv}] 的平均，否则 0]。
//       转移的剩余时间严格变小，故按 t 从 0 到 k 递增计算即可。
//       答案 = (1/n) Σ_u f[u][k]。复杂度 O(k(n+m))。
#include <cstdio>
#include <vector>
using namespace std;

struct Edge {
    int v, t;
};

int main() {
    int n, m, k;
    if (scanf("%d %d %d", &n, &m, &k) != 3) return 0;
    vector<int> c(n + 1), h1(n + 1), h2(n + 1);
    for (int i = 1; i <= n; i++) scanf("%d %d %d", &c[i], &h1[i], &h2[i]);
    vector<vector<Edge>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int x, y, t;
        scanf("%d %d %d", &x, &y, &t);
        adj[x].push_back({y, t});
        adj[y].push_back({x, t});
    }
    // f1[u][t], f2[u][t]：位于 u、剩 t 分钟、尚未玩 u 时的期望开心度
    vector<vector<double>> f1(n + 1, vector<double>(k + 1, 0.0));
    vector<vector<double>> f2(n + 1, vector<double>(k + 1, 0.0));
    for (int t = 0; t <= k; t++) {
        for (int u = 1; u <= n; u++) {
            if (t < c[u]) continue;  // 时间不够玩 u
            int rem = t - c[u];
            double s1 = 0.0, s2 = 0.0;
            int cnt = 0;
            for (const Edge &e : adj[u]) {
                int v = e.v;
                if (rem >= e.t + c[v]) {  // 走得过去且还来得及玩 v
                    s1 += f1[v][rem - e.t];
                    s2 += f2[v][rem - e.t];
                    cnt++;
                }
            }
            f1[u][t] = h1[u] + (cnt ? s1 / cnt : 0.0);
            f2[u][t] = h2[u] + (cnt ? s2 / cnt : 0.0);
        }
    }
    double a1 = 0.0, a2 = 0.0;
    for (int u = 1; u <= n; u++) {
        a1 += f1[u][k];
        a2 += f2[u][k];
    }
    printf("%.5f %.5f\n", a1 / n, a2 / n);
    return 0;
}
