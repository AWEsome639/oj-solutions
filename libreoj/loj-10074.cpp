// LibreOJ #10074 「一本通 3.2 例 3」架设电话线
// USACO 2008 Jan. Silver / POJ 3662 Telephone Lines
//
// 题意：无向图 N 点 P 边，边权 L_i。选一条 1 -> N 的路径，可令路径上
// 至多 K 条边免费，支付剩余边中的最大边权。最小化支付额，即最小化路径上
// 第 K+1 大的边权。无路径输出 -1。
//
// 做法：二分答案 x（候选为 0 与所有边权），判定时把边权 > x 的边记 1、
// 其余记 0，0-1 BFS 求 1 -> N 的最少“贵边”数，若 <= K 则 x 可行。
// 复杂度 O((N + P) log P)。

#include <cstdio>
#include <cstdlib>
#include <vector>
#include <deque>
#include <algorithm>
#include <utility>

int main() {
    int N, P, K;
    if (std::scanf("%d %d %d", &N, &P, &K) != 3) return 0;

    std::vector<int> eu(P), ev(P);
    std::vector<long long> ew(P);
    std::vector<std::vector<std::pair<int, long long> > > adj(N + 1);

    for (int i = 0; i < P; ++i) {
        std::scanf("%d %d %lld", &eu[i], &ev[i], &ew[i]);
        adj[eu[i]].push_back(std::make_pair(ev[i], ew[i]));
        adj[ev[i]].push_back(std::make_pair(eu[i], ew[i]));
    }

    // 单点图：空路径，费用 0。
    if (N == 1) {
        std::printf("0");
        return 0;
    }

    // 先判连通性，不连通直接 -1。
    {
        std::vector<char> vis(N + 1, 0);
        std::vector<int> st;
        st.push_back(1);
        vis[1] = 1;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            for (size_t i = 0; i < adj[u].size(); ++i) {
                int v = adj[u][i].first;
                if (!vis[v]) {
                    vis[v] = 1;
                    st.push_back(v);
                }
            }
        }
        if (!vis[N]) {
            std::printf("-1");
            return 0;
        }
    }

    // 候选答案：0 以及每条边的边权。
    std::vector<long long> vals;
    vals.reserve(P + 1);
    vals.push_back(0);
    for (int i = 0; i < P; ++i) vals.push_back(ew[i]);
    std::sort(vals.begin(), vals.end());
    vals.erase(std::unique(vals.begin(), vals.end()), vals.end());

    const int INF = 0x3f3f3f3f;
    std::vector<int> dist(N + 1);

    // 0-1 BFS：边权 > x 记 1，否则记 0，返回 1 -> N 的最少贵边数。
    // 用 lambda 捕获，C++14 下按引用捕获即可。
    auto feasible = [&](long long x) -> bool {
        std::fill(dist.begin(), dist.end(), INF);
        dist[1] = 0;
        std::deque<int> dq;
        dq.push_back(1);
        while (!dq.empty()) {
            int u = dq.front();
            dq.pop_front();
            int du = dist[u];
            for (size_t i = 0; i < adj[u].size(); ++i) {
                int v = adj[u][i].first;
                int w = (adj[u][i].second > x) ? 1 : 0;
                if (du + w < dist[v]) {
                    dist[v] = du + w;
                    if (w == 0) dq.push_front(v);
                    else dq.push_back(v);
                }
            }
        }
        return dist[N] <= K;
    };

    if (feasible(0)) {
        std::printf("0");
        return 0;
    }

    // vals[0] == 0 不可行，在 [1, vals.size()-1] 中找第一个可行值。
    int lo = 1, hi = (int)vals.size() - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (feasible(vals[mid])) hi = mid;
        else lo = mid + 1;
    }
    std::printf("%lld", vals[lo]);
    return 0;
}
