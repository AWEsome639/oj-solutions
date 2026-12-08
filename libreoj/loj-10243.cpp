// LibreOJ #10243 「一本通 6.7 例 3」移棋子游戏
// 做法：DAG 上单棋子局面的 SG 值 + 多棋子异或和（Sprague-Grundy 定理）
// 复杂度：O(N + M + K)，空间 O(N + M)
//
// ─────────────────────── 推导（全部自证，不引用结论）───────────────────────
// 【1】单个棋子：记 G_u 为「唯一棋子放在 u 上」的游戏。
//   一步沿 (u,v) 走，局面就变成 G_v，故 G_u 的选项集合 = { G_v : (u,v)∈E }。
//   图是 DAG ⇒ 按拓扑逆序递归有底；出度 0 的 u 没有选项，是终止局面（必败）。
//   定义 sg(u) = mex{ sg(v) : (u,v)∈E }，mex(S) = 最小的不属于 S 的非负整数。
//   命题：sg(u)=0 ⇔ G_u 必败；sg(u)>0 ⇔ G_u 必胜。
//   对 u 的拓扑逆序归纳（后继结论先成立）：
//     · sg(u)=0：由 mex 定义 0∉{sg(v)}，即每个后继 sg(v)≠0 ⇒ 每个后继都必胜
//       ⇒ 无论走哪一步都把必胜局面交给对手 ⇒ G_u 必败。
//     · sg(u)=g>0：mex 为 g ⇒ 0,1,...,g-1 都在后继 SG 集合里，特别地存在后继 v
//       使 sg(v)=0 ⇒ 走 (u,v) 就把必败局面交给对手 ⇒ G_u 必胜。
//     · 基态（无出边）：选项集为空，mex(∅)=0，必败，与结论一致。
//   附带性质（下面要用）：任何一步 u→v 都有 sg(v)≠sg(u)，因为 mex 不在选项集合里。
//
// 【2】多棋子：第 i 颗棋子位于 p_i。棋子之间没有任何相互限制（可同格、可分别移动、
//   某颗不能动不影响其它颗），所以整局是 K 个单棋子游戏的不交并 G_{p_1}+…+G_{p_K}。
//   SG 定理：sg(G+H) = sg(G) xor sg(H)。自证：
//     记 x = sg(G) xor sg(H)。
//     ① 任意一步只动一个分量，该分量 SG 必变（见【1】末条），故新异或值 ≠ x
//        ⇒ 从 x 出发一步走不到 x。
//     ② 任取 y 满足 0 ≤ y < x，设 x、y 最高不同二进制位为 b（x 该位 1，y 该位 0）。
//        两个分量中必有一个分量其 SG 的第 b 位为 1，设它为 G，g=sg(G)。
//        令 g' = g xor x xor y。最高不同位是 b 且 g 第 b 位为 1 ⇒ g' < g；
//        由 mex 定义，所有 t<g 都出现在 G 的选项 SG 中，故 G 能一步走到 SG 为 g' 的选项。
//        走完后总和 = g' xor sg(H) = (g xor x xor y) xor sg(H) = y（因 x = g xor sg(H)）。
//        ⇒ 对每个 y<x 都能一步到达。
//     ①②合起来：x 的后继 SG 集合不含 x，且包含所有小于 x 的数 ⇒ 总 SG 恰为 x。
//   由【1】的判据：先手必胜 ⇔ x = sg(p_1) xor … xor sg(p_K) ≠ 0。
//
// 【3】计算：Kahn 拓扑排序得到顺序，按逆序求 sg（保证后继先算完）。
//   mex 用时间戳数组：对每个 u 把后继的 sg 标成当前戳，再从小到大找第一个没被标的数。
//   每个点 while 循环次数 = mex+1 ≤ 不同后继 SG 个数+1 ≤ 出度+1，总和 O(N+M)。
//
// 【4】边界：N≤2000，拓扑排序迭代实现，无递归深度问题；M≤6000，允许重边
//   （重边不改变选项集合，入度/出度计数一致，故不影响结果）。全程无 clamp，
//   无 int 移位运算（不会触发 b≥32 的 UB）。

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, K;
    if (!(cin >> N >> M >> K)) return 0;

    vector<vector<int>> out(N + 1);
    vector<int> indeg(N + 1, 0);
    for (int i = 0; i < M; ++i) {
        int x, y;
        cin >> x >> y;
        out[x].push_back(y);
        ++indeg[y];
    }

    // Kahn 拓扑排序（题目保证 DAG，故 topo 长度必为 N）
    vector<int> topo;
    topo.reserve(N);
    queue<int> q;
    for (int u = 1; u <= N; ++u)
        if (indeg[u] == 0) q.push(u);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        topo.push_back(u);
        for (int v : out[u])
            if (--indeg[v] == 0) q.push(v);
    }

    // 逆拓扑序求 SG；mark 用时间戳避免逐点清空
    vector<int> sg(N + 1, 0);
    vector<int> mark(N + 2, 0);
    int stamp = 0;
    for (int idx = (int)topo.size() - 1; idx >= 0; --idx) {
        int u = topo[idx];
        ++stamp;
        for (int v : out[u]) mark[sg[v]] = stamp;
        int g = 0;
        while (mark[g] == stamp) ++g;
        sg[u] = g;
    }

    int xorsum = 0;
    for (int i = 0; i < K; ++i) {
        int p;
        cin >> p;
        xorsum ^= sg[p];
    }

    cout << (xorsum != 0 ? "win" : "lose") << '\n';
    return 0;
}
