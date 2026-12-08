// UOJ #504 【JOISC2020】变色龙 — 函数式交互题（含 chameleon.h，无 main）
//
// 模型（与上一版一致，出处见 uoj-504b.md）：
//   令「Query({i,j}) = 1」连无向边得图 G。边 ∈ {同色对, 单向喜欢}；互相喜欢 ⇒ Query=2 无边。
//   ⇒ 度数只能是 1 或 3：度 1 ⟺ L_v = L^{-1}_v，唯一邻居 = 同色对；
//     度 3 ⟺ 三邻居 = {同色对, L_v, L^{-1}_v}。
//   独立集引理：S 内 G 无边、v∉S 时 Query({v}∪S) = |S|+1 ⟺ v 与 S 无边。
//     （"⇒" 侧已逐类穷举：任何一条关系都会让两个成员显示同一原色，故显示色数严格减少。）
//
// 本版相对上一版的三处查询压缩（正确性不改，只改"怎么问"）：
//  [P1] 前缀二分：在同一层只发 1 个查询（问左半），右半是否有边由"左半无 ⇒ 全在右半"免费得出，
//       消除上一版"每层问两半"的废查询；边本身逐条按最小下标逼出，每次只用 log 次查询。
//  [P2] （已试并撤回）"deg 奇 ⇒ class0 为 0/2 条时 class1 条数可推"：不成立——
//       v 的邻居可能全部是下标更大的点，class0 空并不蕴含 class1 有边，会退化出 0 邻居点。
//  [P3] 满 3 度即停：一旦凑满 3 个邻居立刻放弃后续类，不再发查询。
#include "chameleon.h"
#include <vector>
#include <algorithm>

namespace {

int n2;                       // 2N
std::vector<int> cls;         // G 的 2-染色（= 性别划分，每个类都是独立集）
std::vector<int> adj[1005];   // 图 G
std::vector<int> lovev;       // 度数 3 点求出的 L_v

// v 与独立集 S 区间 [lo,hi) 之间是否有边（1 次查询）
bool hasEdgeTo(int v, const std::vector<int> &S, int lo, int hi) {
    int m = hi - lo;
    if (m <= 0) return false;
    std::vector<int> q;
    q.reserve((size_t)m + 1);
    q.push_back(v);
    for (int i = lo; i < hi; i++) q.push_back(S[i]);
    return Query(q) < m + 1;          // 显示色数 < 元素数 ⟺ 命中至少一条关系
}

// 找出 v 在独立集 S 中的邻居，追加到 out（全局至多 3 个）。
// exact > 0 : 已知 S 中恰有 exact 条边（可省整集查询与最后一次后缀判定）
// nonEmpty  : 已知 S 中至少有 1 条边（可省整集查询）
int findAll(int v, const std::vector<int> &S, std::vector<int> &out,
            int exact, bool nonEmpty) {
    int n = (int)S.size();
    if (n == 0 || out.size() >= 3) return 0;
    if (!nonEmpty && exact <= 0) {
        if (!hasEdgeTo(v, S, 0, n)) return 0;       // [P1] 整集一次：无边直接返回
    }
    int got = 0;
    int lo = 0;
    while (lo < n && out.size() < 3 && (exact <= 0 || got < exact)) {
        // 已知 [lo,n) 内有边：二分最小下标，每层仅 1 次查询
        int a = lo, b = n - 1;
        while (a < b) {
            int mid = (a + b) >> 1;
            if (hasEdgeTo(v, S, a, mid + 1)) b = mid;
            else a = mid + 1;
        }
        out.push_back(S[a]);
        got++;
        lo = a + 1;
        if (lo >= n || out.size() >= 3 || (exact > 0 && got >= exact)) break;
        if (!hasEdgeTo(v, S, lo, n)) break;         // [P1] 后缀无更多邻居
    }
    return got;
}

// 对 G（前 v 个点）重做 2-染色，保证两个颜色类都是独立集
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

    std::vector<int> cnt(n2 + 1, 0);            // 已找出的度数
    for (int v = 1; v <= n2; v++) {
        std::vector<int> nb;
        // 两个染色类都是独立集；已满 3 度的点不可能再与 v 相邻，直接移出候选集
        std::vector<int> L0, L1;
        for (int u = 1; u < v; u++)
            if (cnt[u] < 3) (cls[u] == 0 ? L0 : L1).push_back(u);
        findAll(v, L0, nb, 0, false);
        if (nb.size() < 3) findAll(v, L1, nb, 0, false);   // [P3] 满 3 度即停
        for (size_t i = 0; i < nb.size(); i++) {
            adj[v].push_back(nb[i]);
            adj[nb[i]].push_back(v);
            cnt[v]++; cnt[nb[i]]++;
        }
        if (!nb.empty()) cls[v] = cls[nb[0]] ^ 1; else cls[v] = 0;
        bool bad = false;
        for (size_t i = 1; i < nb.size(); i++)
            if (cls[nb[i]] != cls[nb[0]]) { bad = true; break; }
        if (bad) { cls[v] = -1; recolor(v); }
    }

    // 度数 3 的点：3 次查询定出 L_v 与 {同色对, L^{-1}_v}
    std::vector<int> partner(n2 + 1, 0);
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
        partner[v] = x;
        adj[v].push_back(x); adj[v].push_back(y);
        adj[v][0] = z;
    }
    std::vector<int> inv(n2 + 1, 0);
    for (int v = 1; v <= n2; v++) if (deg3[v]) inv[lovev[v]] = v;
    for (int v = 1; v <= n2; v++) {
        if (!deg3[v]) continue;
        int x = adj[v][adj[v].size() - 2], y = adj[v].back();
        int inlover = inv[v];
        partner[v] = (x == inlover) ? y : x;
    }
    for (int v = 1; v <= n2; v++)
        if (partner[v] > v) Answer(v, partner[v]);
}
