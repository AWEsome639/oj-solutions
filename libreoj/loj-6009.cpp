// LibreOJ #6009 「网络流 24 题」软件补丁
//
// 建模（自行推导，见下方证明）：
//   状态 S ⊆ {1..n}：当前软件包含的错误集合，用 n 位二进制整数表示。
//   补丁 i 是一条有向边：B1(i) ⊆ S 且 B2(i) ∩ S = ∅ 时可用，
//   S' = (S \ F1(i)) ∪ F2(i)，边权 = 补丁耗时 t_i > 0。
//   初始 S = 全集（软件一开始含全部 n 个错误），目标 S = ∅。
//   答案 = 从全集到 ∅ 的最短路权；不可达输出 0。
//
// 证明要点：
//   (1) 一条"补丁使用序列"与状态图中一条从全集到 ∅ 的走道一一对应，
//       总耗时 = 走道边权和；故原问题 = 最短路问题。
//   (2) 每个补丁可重复使用：状态图允许重复经过同一条边；又因所有边权
//       严格为正，最短走道必是简单路径（含环可删环降代价），所以"允许
//       重复"不会改变最优值，Dijkstra 在状态图上跑即正确。
//   (3) 正权 ⇒ Dijkstra 成立：某点出堆时其距离已最终（任何更短走道必
//       先经过堆中某点，矛盾）。
//   (4) 自环补丁（F1 ∪ F2 = ∅，状态不变）是正权自环，删去不影响答案。
//
// 复杂度：O(2^n · m log(2^n)) 时间，O(2^n) 内存；n ≤ 20, m ≤ 100，
// 状态数 ≤ 1048576，边数 ≤ 1e8 次位运算，-O2 下可过。
// 距离用 long long：路径上界可超过 int（时间未给上界，最多 2^n 次累加）。

#include <bits/stdc++.h>
using namespace std;

struct Patch {
    int need;     // B1：必须已存在的错误（1 = 必须包含）
    int forbid;   // B2：必须不存在的错误（1 = 必须不包含）
    int fixMask;  // F1：本补丁修复的错误（清零）
    int addMask;  // F2：本补丁新增的错误（置一）
    int cost;     // 耗时
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;   // 空输入防御，正常评测不会触发

    vector<Patch> patches;
    patches.reserve(m);

    for (int i = 0; i < m; ++i) {
        int t;
        string s1, s2;
        cin >> t >> s1 >> s2;

        Patch p;
        p.need = p.forbid = p.fixMask = p.addMask = 0;
        p.cost = t;

        for (int k = 0; k < n; ++k) {
            const int bit = 1 << k;          // n <= 20，1<<k 不会触及 int 的 31 位上限
            if (s1[k] == '+')      p.need   |= bit;   // 必须有该错误
            else if (s1[k] == '-') p.forbid |= bit;   // 必须没有该错误
            if (s2[k] == '-')      p.fixMask |= bit;  // 修复该错误
            else if (s2[k] == '+') p.addMask |= bit;  // 新增该错误
        }

        // 状态不变的补丁：正权自环，永远无用，直接丢弃（不改变最短路）
        if ((p.fixMask | p.addMask) == 0) continue;
        patches.push_back(p);
    }

    const int states = 1 << n;          // n <= 20 ⇒ states <= 1048576
    const int start = states - 1;       // 全集：软件含有全部 n 个错误
    const long long INF = LLONG_MAX / 4;

    vector<long long> dist(states, INF);
    vector<char> settled(states, 0);
    priority_queue<pair<long long, int>,
                   vector<pair<long long, int> >,
                   greater<pair<long long, int> > > pq;

    dist[start] = 0;
    pq.push(make_pair(0LL, start));

    while (!pq.empty()) {
        const pair<long long, int> top = pq.top();
        pq.pop();
        const long long d = top.first;
        const int u = top.second;
        if (settled[u]) continue;
        settled[u] = 1;

        if (u == 0) {                   // 已修好：正权 Dijkstra 首次出堆即最优
            printf("%lld\n", d);
            return 0;
        }

        for (size_t i = 0; i < patches.size(); ++i) {
            const Patch &p = patches[i];
            if ((u & p.need) != p.need) continue;   // 缺少必需错误
            if (u & p.forbid) continue;             // 含不该有的错误
            const int v = (u & ~p.fixMask) | p.addMask;
            const long long nd = d + static_cast<long long>(p.cost);
            if (nd < dist[v]) {
                dist[v] = nd;
                pq.push(make_pair(nd, v));
            }
        }
    }

    // 无解（到不了 ∅）：按题面输出 0
    printf("%lld\n", dist[0] >= INF ? 0LL : dist[0]);
    return 0;
}
