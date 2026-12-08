// UOJ #504 【JOISC2020】变色龙 — 函数式交互题（含 chameleon.h，无 main）
//
// 模型（关键推导，出处见 uoj-504.md）：
//   把「Query({i,j}) = 1」连一条无向边，得到图 G。边只可能是
//     (a) C_i = C_j（同色对，无向）或 (b) 一方单向喜欢另一方（单向）。
//   互相喜欢 -> Query=2，故 G 中无边。于是
//     度数 1  <=> L_v = L^{-1}_v（互相喜欢），唯一邻居就是同色对；
//     度数 3  <=> 单向喜欢两个方向都在，三个邻居 = {同色, L_v, L^{-1}_v}。
//   对独立集 S（G 中两两无边）与 v∉S：
//     Query({v}∪S) = |S|+1  <=>  v 与 S 无边
//   （推导：T = 该集合去掉「L-链起点」，命中任一关系都会让颜色数至少减 1）
//   => 可在独立集上二分，找出 v 的所有邻居（度数 ≤3，O(log) 每边）。
//   维护 G 的二分图 2-染色（一切边都跨性别，故 2-染色 = 性别划分），
//   每个颜色类都是独立集，逐点加入、二分查边。
//   度数 3 的 v：对三邻居取两两 + v 查询，唯一答案为 1 的那对是
//     {同色对, L^{-1}_v}，剩下的那个邻居就是 L_v。全部 L 求出后取逆，
//     即可从该对中剔除 L^{-1}_v，剩下即同色对。
#include "chameleon.h"
#include <vector>
#include <algorithm>

namespace {

int n2;                       // 2N
std::vector<int> cls;         // 2-染色类别 0/1（仅用于构造独立集）
std::vector<int> adj[1005];   // 图 G
std::vector<int> lovev;       // 度数 3 点求出的 L_v

// 在独立集 S 中递归二分，找出 v 的全部邻居（最多 3 个）
void collect(int v, const std::vector<int> &S, std::vector<int> &out) {
    if (S.empty() || out.size() >= 3) return;
    std::vector<int> q;
    q.reserve(S.size() + 1);
    q.push_back(v);
    for (size_t i = 0; i < S.size(); i++) q.push_back(S[i]);
    if (Query(q) == (int)S.size() + 1) return;   // 无边
    if (S.size() == 1) { out.push_back(S[0]); return; }
    size_t h = S.size() / 2;
    std::vector<int> A(S.begin(), S.begin() + h), B(S.begin() + h, S.end());
    collect(v, A, out);
    if (out.size() < 3) collect(v, B, out);
}

// 对 G（前 v 个点）重新做一遍 2-染色，保证两个类都是独立集
void recolor(int v) {
    std::vector<int> st;
    for (int i = 1; i <= v; i++) cls[i] = -1;
    for (int s = 1; s <= v; s++) {
        if (cls[s] != -1) continue;
        cls[s] = 0; st.clear(); st.push_back(s);
        while (!st.empty()) {
            int u = st.back(); st.pop_back();
            for (size_t k = 0; k < adj[u].size(); k++) {
                int w = adj[u][k];
                if (w > v) continue;
                if (cls[w] == -1) { cls[w] = cls[u] ^ 1; st.push_back(w); }
            }
        }
    }
}

} // namespace

void Solve(int N) {
    n2 = 2 * N;
    cls.assign(n2 + 1, -1);
    lovev.assign(n2 + 1, 0);
    for (int i = 1; i <= n2; i++) adj[i].clear();

    std::vector<int> cnt(n2 + 1, 0);        // 已找出的度数
    for (int v = 1; v <= n2; v++) {
        std::vector<int> nb;
        // 两个染色类都是独立集，分别二分（两类可能各含邻居）。
        // 剪枝：已满 3 度的点不可能再与 v 相邻，直接移出候选集。
        std::vector<int> L0, L1;
        for (int u = 1; u < v; u++)
            if (cnt[u] < 3) (cls[u] == 0 ? L0 : L1).push_back(u);
        collect(v, L0, nb);
        collect(v, L1, nb);
        for (size_t i = 0; i < nb.size(); i++) {
            adj[v].push_back(nb[i]);
            adj[nb[i]].push_back(v);
            cnt[v]++; cnt[nb[i]]++;
        }
        if (!nb.empty()) cls[v] = cls[nb[0]] ^ 1; else cls[v] = 0;
        // 若本次加入让染色失效（邻居跨两类），整体重染
        bool bad = false;
        for (size_t i = 1; i < nb.size(); i++)
            if (cls[nb[i]] != cls[nb[0]]) { bad = true; break; }
        if (bad) { cls[v] = -1; recolor(v); }
    }

    // 度数 3 的点：3 次查询定出 L_v 与 {同色对, L^{-1}_v}
    std::vector<int> partner(n2 + 1, 0);   // 同色对
    std::vector<char> deg3(n2 + 1, 0);
    for (int v = 1; v <= n2; v++) {
        if (adj[v].size() == 1) { partner[v] = adj[v][0]; continue; }
        deg3[v] = 1;
        int a = adj[v][0], b = adj[v][1], c = adj[v][2];
        int pr = -1;
        int tri[3][2] = {{a, b}, {a, c}, {b, c}};
        for (int t = 0; t < 3; t++) {
            std::vector<int> q; q.push_back(v); q.push_back(tri[t][0]); q.push_back(tri[t][1]);
            if (Query(q) == 1) { pr = t; break; }
        }
        if (pr < 0) pr = 0;                     // 理论上必存在，兜底
        int x = tri[pr][0], y = tri[pr][1];
        int z = (x == a || y == a) ? ((x == b || y == b) ? c : b) : a;
        lovev[v] = z;                            // z = L_v
        // 记录候选对，待 L 全求完后取逆判定
        partner[v] = x;                          // 暂存，稍后修正
        // 把 (x,y) 与 (z) 存到辅助数组
        adj[v].push_back(x); adj[v].push_back(y); // 复用：末两位是候选对
        adj[v][0] = z;
    }
    // 取 L 的逆：inv[L_v] = v
    std::vector<int> inv(n2 + 1, 0);
    for (int v = 1; v <= n2; v++) if (deg3[v]) inv[lovev[v]] = v;
    for (int v = 1; v <= n2; v++) {
        if (!deg3[v]) continue;
        int z = adj[v][0];
        int x = adj[v][adj[v].size() - 2], y = adj[v].back();
        (void)z;
        // 候选对 {x,y} = {同色, L^{-1}_v}；L^{-1}_v = inv[v]
        int inlover = inv[v];
        partner[v] = (x == inlover) ? y : x;
    }
    for (int v = 1; v <= n2; v++)
        if (partner[v] > v) Answer(v, partner[v]);
}
