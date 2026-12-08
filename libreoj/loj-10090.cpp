// LibreOJ #10090 「一本通 3.4 练习 2」布局 Layout   (USACO 2005 Dec. Gold "Layout")
// 差分约束系统 / 最短路
//
// ============================ 一、建模（自己推的方向） ============================
// 变量 P_1..P_N，三类约束：
//   (1) 单调   P_i     <= P_{i+1}          （队伍按编号排，可能同点）
//   (2) 好基友 P_B     <= P_A + D          （P_B - P_A <= D）
//   (3) 情敌   P_B     >= P_A + D   <=>    P_A <= P_B - D   （P_B - P_A >= D）
//
// 差分约束的标准形式是 x_v <= x_u + w（边 u->v 权 w），因为它与最短路的三角不等式
// dist[v] <= dist[u] + w 同形。所以建边的方向判据是：
//       **被约束（写在 <= 左边）的那个变量 = 箭头头 v，作为加数的那个变量 = 箭头尾 u。**
//   (2) P_B <= P_A + D        => 边 A -> B，权 D
//   (3) P_B >= P_A + D <=> P_A <= P_B - D  => 边 B -> A，权 -D   （注意是"反着"指）
//   (1) P_i <= P_{i+1} + 0    => 边 (i+1) -> i，权 0
//       （注意：单调链的箭头是从大编号 i+1 指回小编号 i 的，与 ML 边的前向箭头相反，
//         这一步最容易写反 —— 写反成 i -> i+1 就等于声明 P_{i+1} <= P_i，样例立刻变 7 而不是 27）
// 于是：ML 边向前跳（编号增），MD 边向后跳（编号减），单调边逐格向后走。
// 1 到 N 的可达路径必然是"向前跳的 ML 边"与"向后跳的 MD/单调边"交替拼出来的，
// 这条路径的权就是 P_N - P_1 的一个上界（样例里 1->3(10), 3->2(-3), 2->4(20) 合计 27）。
//
// ============================ 二、三种输出情形的判定 ============================
// 定理（差分约束-最短路对偶）：系统 {x_v - x_u <= w_e} 有解 <=> 有向图 G 无负环；
// 且此时对任意解都有 x_v - x_u <= dist(u,v)（u 可达 v），而 x_v = dist(s,v) 取等。
// 又因为所有约束都只含变量之差，整体平移 P_i -> P_i + t 不破坏任何约束，
// 所以令 P_1 = 0 是 WLOG，答案就是 dist(1,N)。
//
//   (a) -1（无解）：G 中存在负环。
//       **必须全局检测**，不能只从 1 出发！反例：N=4, ML=(2,4,1), MD=(2,4,5)，
//       约束 P4-P2<=1 与 P4-P2>=5 在 {2,4} 上直接矛盾，而 1 号点没有任何出边
//       （能离开 1 的只有 ML 边 1->B 或... 没有），从 1 出发的 SPFA 永远看不到这个环，
//       会误判 -2。做法：虚拟源点 0，0->v 权 0（等价于把 d[] 全置 0）跑满 N 轮
//       Bellman-Ford，第 N 轮仍能松弛 <=> 负环。0 没有入边，任何环都不经过 0，
//       所以这恰好就是原图的负环。
//   (b) -2（有解但可无穷远）：在 (a) 已排除的前提下，dist(1,N) = +infinity，
//       即 1 到 N 不可达 -- 没有任何约束链把 P_N - P_1 顶住。此时把 N 那一侧
//       单独往上抬，P_1 不变（平移不变性保证 P_1 可以继续钉在 0），距离无上界。
//       顺序不能反：可达性/最短路只在"无负环"时才有意义。
//   (c) 否则答案 = dist(1,N)。
//       dist(1,N) 不可能是负的（可行解必满足 P_N - P_1 >= 0，而它是所有解的上界）；
//       若真算出负数，那是 bug，不是需要 clamp 的情形 —— 本程序不做任何 clamp。
//
// ============================ 三、复杂度 ============================
// 边数 E = (N-1) + M_L + M_D <= 21000（N<=1000, M_L,M_D<=10^4）。
// 两遍 Bellman-Ford，各 O(N*E)（带提前退出）：
//   总时间 O(N * (N + M_L + M_D)) ~ 4.2e7 次松弛，空间 O(N + E)。
// 最短路权值绝对值 <= (N-1)*1e6 = 9.99e8，仍用 long long + INF = 1<<60 做保守，
// 既不溢出也不需要 clamp。全程无位移运算，不涉及 int >> b 的 UB。
#include <bits/stdc++.h>

using namespace std;

struct Edge {
    size_t u, v;       // u -> v，权 w，表示 P_v <= P_u + w
    long long w;
};

int main() {
    int N, ML, MD;
    if (scanf("%d %d %d", &N, &ML, &MD) != 3) return 0;

    vector<Edge> edges;
    edges.reserve((size_t)ML + (size_t)MD + (size_t)(N > 0 ? N - 1 : 0));

    // 单调性 P_i <= P_{i+1}  =>  P_i - P_{i+1} <= 0  =>  边 (i+1) -> i，权 0
    for (int i = 1; i + 1 <= N; ++i)
        edges.push_back(Edge{(size_t)(i + 1), (size_t)i, 0});

    // 好基友：P_B - P_A <= D  =>  边 A -> B，权 D
    for (int i = 0; i < ML; ++i) {
        int A, B; long long D;
        if (scanf("%d %d %lld", &A, &B, &D) != 3) return 0;
        edges.push_back(Edge{(size_t)A, (size_t)B, D});
    }

    // 情敌：P_B - P_A >= D  <=>  P_A - P_B <= -D  =>  边 B -> A，权 -D
    for (int i = 0; i < MD; ++i) {
        int A, B; long long D;
        if (scanf("%d %d %lld", &A, &B, &D) != 3) return 0;
        edges.push_back(Edge{(size_t)B, (size_t)A, -D});
    }

    // ---- 第一遍：全局负环检测（虚拟源点 0 -> 所有点，权 0，即 d[] 全零初始化）----
    vector<long long> d((size_t)N + 1, 0);
    bool negCycle = false;
    for (int it = 0; it < N; ++it) {
        bool updated = false;
        for (size_t k = 0; k < edges.size(); ++k) {
            const Edge &e = edges[k];
            long long nd = d[e.u] + e.w;
            if (nd < d[e.v]) { d[e.v] = nd; updated = true; }
        }
        if (!updated) break;                 // 已收敛，无负环
        if (it == N - 1) negCycle = true;    // 第 N 轮还能松弛 => 负环
    }
    if (negCycle) { printf("-1\n"); return 0; }

    // ---- 第二遍：从 1 出发求最短路，max(P_N - P_1) = dist(1,N) ----
    const long long INF = 1LL << 60;
    vector<long long> f((size_t)N + 1, INF);
    f[1] = 0;
    for (int it = 0; it + 1 < N; ++it) {     // 无负环，N-1 轮必收敛
        bool updated = false;
        for (size_t k = 0; k < edges.size(); ++k) {
            const Edge &e = edges[k];
            if (f[e.u] == INF) continue;
            long long nd = f[e.u] + e.w;
            if (nd < f[e.v]) { f[e.v] = nd; updated = true; }
        }
        if (!updated) break;
    }

    if (f[(size_t)N] == INF) printf("-2\n");          // 有解但 P_N - P_1 无上界
    else                     printf("%lld\n", f[(size_t)N]);  // 有界，直接输出（不 clamp）
    return 0;
}
