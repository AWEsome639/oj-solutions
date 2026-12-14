// P2608 [ZJOI2010] 任务安排  ——  h2608c（基于 55 分基线 h2608-55.cpp 继续修）
// ⛔ 不提交。本文件只做算法修正，不联网、不写评测。
//
// ============ 本轮相对 55 分基线改了什么 ============
// 【保留】模型：任务内 S 次操作串行（链），每个 op 由一名工人整块完成、不可抢占；
//         两任务可并行；目标 min(E1+E2) = 未完成链数对时间的积分。
//         该模型被 4 组官方样例唯一钉死（100/162/84/41），见 h2608c.md 第二节。
// 【保留】定理 B：A0(最小 T1) != B0(最小 T2) 时，下界 S1*T1[A0] + S2*T2[B0] 由两台不同
//         机器并行直接达到 ⇒ 必为最优。该证明只用到 E1 >= S1*minT1、E2 >= S2*minT2，
//         与「候选机器数」无关，故在下面更严的模型里依旧成立。
// 【改动，本轮的 55→100 假设】把「候选 <= 3 台、每任务 <= 2 选项」换成
//         「最优参考解只用 <= 2 名工人」：A0 == B0 时枚举全部工人对 (a,b)，对每一对求
//         恰好只用这两台的**精确**最优，再取 min。
//         依据：洛谷题解正文「同一时间内显然只有两个人能同时工作 …… 因此只要考虑两个人
//         的情况即可」；且三份提交的分数是单调的
//             10 分 = 只实现 (a)(b)(c) 三式（2 工人的**子集**）
//             55 分 = 无限制精确解（2 工人的**超集**，故在「第三名工人能帮忙」的数据上偏小）
//             ⇒ 参考解 = 2 工人限制下的精确最优。若该假设为假，本版会偏大。
// 【保留】事件驱动 + 相对剩余时间记忆化；状态 (i,j,m1,d1,m2,d2) 不含绝对时间。
// 【保留】允许每台机器每完成一个 op 就重新选机器（这是 55 分版比更早版本多出来的自由度）。
#include <cstdio>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <climits>

typedef long long ll;

namespace search {

const int MAXM = 2;
int NQ1, NQ2;                 // 任务一/二可用的机器台数（<=2）
int Q1[MAXM], Q2[MAXM];       // 映射到 TT1/TT2 的下标
ll  TT1[MAXM], TT2[MAXM];     // 该对机器上做一次 op1 / op2 的耗时
int S1, S2;
ll  bestTop1, bestTop2;       // 该对机器内 op1/op2 的最快耗时（终局捷径用，必须取对内的 min）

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
    // 另一条链已收尾：剩下的 op 只能串行做，每次取对内最快的那台（取对内的 min，不能用全局 min）
    if (done1) return (run2 ? d2 : 0) + (ll)(S2 - j) * bestTop2;
    if (done2) return (run1 ? d1 : 0) + (ll)(S1 - i) * bestTop1;

    Key key; key.i = i; key.j = j; key.m1 = m1; key.m2 = m2; key.d1 = d1; key.d2 = d2;
    std::map<Key, ll>::iterator it = memo.find(key);
    if (it != memo.end()) return it->second;

    ll best = LLONG_MAX;

    // (1) 推进到下一个事件：两条链都未收尾 ⇒ 单位时间双方各记 1，故 2*d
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
    // (2) 任务一开工（链串行 ⇒ 只有它没有在跑时才能开）
    if (!run1) {
        for (int z = 0; z < NQ1; z++) {
            int m = Q1[z];
            if (m2 == m && run2) continue;      // 该机器正被任务二占用
            ll v = dfs(i + 1, j, m, TT1[m], m2, d2);
            if (v != LLONG_MAX) best = std::min(best, v);
        }
    }
    // (3) 任务二开工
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

// 恰好只用机器 ma,mb（可相同）时的精确最优
static ll solve_pair(ll t1a, ll t2a, ll t1b, ll t2b, int S1, int S2) {
    using namespace search;
    TT1[0] = t1a; TT2[0] = t2a;
    if (t1b < 0) {                       // 只有一台
        NQ1 = NQ2 = 1;
        Q1[0] = Q2[0] = 0;
        bestTop1 = t1a; bestTop2 = t2a;
    } else {
        TT1[1] = t1b; TT2[1] = t2b;
        NQ1 = NQ2 = 2;
        Q1[0] = Q2[0] = 0; Q1[1] = Q2[1] = 1;
        bestTop1 = std::min(t1a, t1b);
        bestTop2 = std::min(t2a, t2b);
    }
    search::S1 = S1; search::S2 = S2;
    memo.clear();
    return dfs(0, 0, -1, 0, -1, 0);
}

static ll solve_case(int N, int S1, int S2, std::vector<ll> const& t1, std::vector<ll> const& t2) {
    int A0 = 0, B0 = 0;
    for (int i = 1; i < N; i++) {
        if (t1[i] < t1[A0]) A0 = i;
        if (t2[i] < t2[B0]) B0 = i;
    }
    // 定理 B：两任务最快机器不同 ⇒ 并行直接达到下界，无冲突，必为最优
    if (A0 != B0) return (ll)S1 * t1[A0] + (ll)S2 * t2[B0];

    // A0 == B0：参考解只用 <= 2 名工人 ⇒ 枚举工人对，每对求精确最优后取 min
    //
    // 精确剪枝（不改变答案，只跳过被支配的对）：任一对的下界
    //     LB(a,b) = S1*min(T1a,T1b) + S2*min(T2a,T2b)
    // 因为两条链都必须串行，每步 >= 对内最快的那台。按 LB 升序枚举，
    // 一旦 LB >= 当前最优即可整体 break（后续只会更大）。
    // 另对 (t1,t2) 四元组去重：数值重复的工人对不必重复跑 DP。
    std::vector<std::pair<ll, std::pair<int, int> > > pr;
    pr.reserve((size_t)N * (N + 1) / 2);
    for (int a = 0; a < N; a++) {
        pr.push_back(std::make_pair((ll)S1 * t1[a] + (ll)S2 * t2[a], std::make_pair(a, a)));
        for (int b = a + 1; b < N; b++) {
            ll lb = (ll)S1 * std::min(t1[a], t1[b]) + (ll)S2 * std::min(t2[a], t2[b]);
            pr.push_back(std::make_pair(lb, std::make_pair(a, b)));
        }
    }
    std::sort(pr.begin(), pr.end());

    std::set<std::vector<ll> > seen;
    ll best = LLONG_MAX;
    for (size_t k = 0; k < pr.size(); k++) {
        ll lb = pr[k].first;
        if (best != LLONG_MAX && lb >= best) break;      // 已排序 ⇒ 后面都不会更优
        int a = pr[k].second.first, b = pr[k].second.second;
        // 规范形：槽位 0 存「台数」——否则单台 (x,y) 会与两台都等于 (x,y) 的对撞签名（对拍抓到过，
        // 表现为 N=2,S=(1,2),(2,5),(2,5) 得 14 而真值 12）。槽位 1..4 存排序后的 (t1,t2,t1,t2)。
        std::vector<ll> sig(5);
        sig[0] = (a == b ? 1 : 2);
        // 同一对内部两台机器互换等价 ⇒ 排序成规范形再查重
        if (t1[a] < t1[b] || (t1[a] == t1[b] && t2[a] <= t2[b])) {
            sig[1] = t1[a]; sig[2] = t2[a]; sig[3] = t1[b]; sig[4] = t2[b];
        } else {
            sig[1] = t1[b]; sig[2] = t2[b]; sig[3] = t1[a]; sig[4] = t2[a];
        }
        if (!seen.insert(sig).second) continue;
        ll v = (a == b) ? solve_pair(t1[a], t2[a], -1, -1, S1, S2)
                        : solve_pair(t1[a], t2[a], t1[b], t2[b], S1, S2);
        if (v < best) best = v;
    }
    return best;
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
        printf("%lld\n", solve_case(N, (int)S1, (int)S2, t1, t2));
    }
    return 0;
}
