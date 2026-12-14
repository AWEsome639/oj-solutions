// P2608 [ZJOI2010] 任务安排   ——  55 分基线（2026-12-01 14:15 从 Hydro record/6b0917288058a388d6cba303 抢救）
// 原提交 55 Wrong Answer（NOT 100）—— 这是「已知最好版本」，改动前必须先保它。
//
// ============ 它自带的根因分析（原注释逐字保留） ============
// 【哪些是题面明写的 / 哪些是推断】
//  明写：① 每个 op 只由一名工人完成（不可拆分）② 工人同一时刻只做一项、不可抢占
//        ③ 所有人从 0 秒开始 ④ 目标 min(E1+E2) ⑤ S 是次数不是时间
//  推断：⑥ 同一任务内的 S 次操作必须串行（题面没写！）
//        ⑦ 两任务可并行        ⑧ 阶段一里「一方占一台、中途不换机」
//  ⇒ ⑥ 被样例钉死（第 4 组若 4 次 op1 可并行，w1 在 0-7 做掉一次 ⇒ 18+18=36 < 41，
//     官方 41 只可能来自链），⑦ 无需推断（题面无「任务间有依赖」）。
//  ⇒ ⑧ 是错的！这就是 #1 的根因。
//
// ============ 根因 ============
// b 版定理 (2) 断言「阶段一双方各占一台、中途不换机器」。**该断言为假**：
// 最优解可以在阶段一里「双方在同一时刻交换机器」，b 版枚举不到，于是答案偏大。
// 最小反例（N=2, S1=S2=3, 工人 =(T1,T2) = (8,6) 和 (5,4)）：
//   两任务的最快机器都是 w2(5,4)，b 版得 33；真实最优 32：
//     w1: 任务一 op#1 [0,8]                    （用慢机器拖住，让 w2 先跑任务二）
//     w2: 任务二 op#1 [0,4] op#2 [4,8]
//     t=8 交换：任务二转 w1 [8,14] ⇒ E2=14；任务一转 w2 [8,13][13,18] ⇒ E1=18
//     E1+E2 = 32  <  b 版的 33
//
// ============ 本版做法 ============
//  定理 A（保留，正确）：任一任务只会用它自己度量下最快的两台机器。
//  定理 B（新）：若 A0 != B0（两任务最快机器不同），下界 S1*T1[A0]+S2*T2[B0] 可直接达到 ⇒ 这就是答案。
//  定理 C（新）：只有 A0 == B0 时才需要搜。此时候选机器 <= 3 台，每任务只有 2 个选择。
//  在 C 上做「事件驱动 + 相对剩余时间」记忆化精确搜索；允许「交换机器」——这正是 b 版缺的那一步。
#include <cstdio>
#include <vector>
#include <map>
#include <algorithm>
#include <climits>

typedef long long ll;

namespace search {

const int MAXM = 3;
int NQ1, NQ2;
int Q1[MAXM], Q2[MAXM];
ll  TT1[MAXM], TT2[MAXM];
int S1, S2;
ll  bestTop1, bestTop2;

struct Key {
    int i, j, m1, m2;
    ll d1, d2;
    bool operator<(Key const& o) const {
        if (i != o.i) return i < o.i;
        if (j != o.j) return j < o.j;
        if (m1 != o.m1) return m1 < o.m1;
        if (m2 != o.m2) return m2 < o.m2;
        if (d1 != o.d1) return d1 < o.d1;
        return d2 < o.d2;
    }
};

std::map<Key, ll> memo;

ll dfs(int i, int j, int m1, ll d1, int m2, ll d2) {
    if (m1 >= 0 && d1 <= 0) { m1 = -1; d1 = 0; }
    if (m2 >= 0 && d2 <= 0) { m2 = -1; d2 = 0; }
    bool run1 = (m1 >= 0), run2 = (m2 >= 0);
    bool done1 = (i == S1 && !run1), done2 = (j == S2 && !run2);
    if (done1 && done2) return 0;
    if (done1) return (run2 ? d2 : 0) + (ll)(S2 - j) * bestTop2;
    if (done2) return (run1 ? d1 : 0) + (ll)(S1 - i) * bestTop1;

    Key key; key.i = i; key.j = j; key.m1 = m1; key.m2 = m2; key.d1 = d1; key.d2 = d2;
    std::map<Key, ll>::iterator it = memo.find(key);
    if (it != memo.end()) return it->second;

    ll best = LLONG_MAX;

    ll d = LLONG_MAX;
    if (run1) d = std::min(d, d1);
    if (run2) d = std::min(d, d2);
    if (d != LLONG_MAX && d > 0) {
        int nm1 = m1, nm2 = m2; ll nd1 = d1, nd2 = d2;
        if (run1) { nd1 -= d; if (nd1 <= 0) { nm1 = -1; nd1 = 0; } }
        if (run2) { nd2 -= d; if (nd2 <= 0) { nm2 = -1; nd2 = 0; } }
        ll v = dfs(i, j, nm1, nd1, nm2, nd2);
        if (v != LLONG_MAX) best = std::min(best, 2 * d + v);
    }
    if (!run1) {
        for (int z = 0; z < NQ1; z++) {
            int m = Q1[z];
            if (m2 == m && run2) continue;
            ll v = dfs(i + 1, j, m, TT1[m], m2, d2);
            if (v != LLONG_MAX) best = std::min(best, v);
        }
    }
    if (!run2) {
        for (int z = 0; z < NQ2; z++) {
            int m = Q2[z];
            if (m1 == m && run1) continue;
            ll v = dfs(i, j + 1, m1, d1, m, TT2[m]);
            if (v != LLONG_MAX) best = std::min(best, v);
        }
    }
    memo[key] = best;
    return best;
}

} // namespace search

static ll solve_case(int N, ll a, ll b, std::vector<ll> const& t1, std::vector<ll> const& t2) {
    std::vector<int> id1(N), id2(N);
    for (int i = 0; i < N; i++) { id1[i] = i; id2[i] = i; }
    std::sort(id1.begin(), id1.end(), [&](int p, int q) {
        return t1[p] != t1[q] ? t1[p] < t1[q] : p < q; });
    std::sort(id2.begin(), id2.end(), [&](int p, int q) {
        return t2[p] != t2[q] ? t2[p] < t2[q] : p < q; });

    int A0 = id1[0], A1 = (N > 1 ? id1[1] : id1[0]);
    int B0 = id2[0], B1 = (N > 1 ? id2[1] : id2[0]);

    if (A0 != B0) return a * t1[A0] + b * t2[B0];

    int ms[3]; int M = 0;
    ms[M++] = A0;
    if (A1 != A0) ms[M++] = A1;
    if (B1 != A0 && B1 != A1) ms[M++] = B1;
    std::vector<int> idx(N, -1);
    for (int k = 0; k < M; k++) idx[ms[k]] = k;

    search::NQ1 = (A1 != A0 ? 2 : 1);
    search::Q1[0] = idx[A0]; search::Q1[1] = idx[A1];
    search::NQ2 = (B1 != B0 ? 2 : 1);
    search::Q2[0] = idx[B0]; search::Q2[1] = idx[B1];
    for (int k = 0; k < M; k++) { search::TT1[k] = t1[ms[k]]; search::TT2[k] = t2[ms[k]]; }
    search::S1 = (int)a; search::S2 = (int)b;
    search::bestTop1 = t1[A0]; search::bestTop2 = t2[B0];
    search::memo.clear();
    return search::dfs(0, 0, -1, 0, -1, 0);
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T-- > 0) {
        int N; ll S1, S2;
        if (scanf("%d %lld %lld", &N, &S1, &S2) != 3) return 0;
        std::vector<ll> t1(N), t2(N);
        for (int i = 0; i < N; i++) {
            if (scanf("%lld %lld", &t1[i], &t2[i]) != 2) return 0;
        }
        printf("%lld\n", solve_case(N, S1, S2, t1, t2));
    }
    return 0;
}
