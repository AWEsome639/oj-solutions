// UOJ #818 【NOI2023】贸易
// 普通题（非交互、非 SPJ）：stdin -> stdout，答案 mod 998244353
//
// 做法（单源最短路 + 全部源求和）
//   图：城市 1..2^n-1。第一类边 i -> i/2（权 a_i，只能向上）；第二类边 u -> v（u 是 v 的祖先）。
//   dist(x,y) 仅在 y 可达 x 时非零（不可达按 0 计，x==y 为 0）。
//   对每个源 x 跑一次 Dijkstra（两类边惰性展开），把所有可达 y 的 dist 累加。
//
// 复杂度：O(V * (V + m) * log V)，V = 2^n-1。
//   n<=12（V=4095）可行；n=16/18 全量数据会超时，不是 O(log) 算法。

#include <cstdio>
#include <vector>
#include <queue>
#include <utility>
#include <functional>

static const long long MOD = 998244353LL;
static const long long INF = (long long)4e18;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    int V = (1 << n) - 1;              // 城市数
    std::vector<int> a(V + 1, 0);      // a[i] = i -> i/2 的边长
    std::vector<long long> S(V + 1, 0);
    for (int i = 2; i <= V; ++i) {
        scanf("%d", &a[i]);
        S[i] = S[i >> 1] + a[i];
    }

    // 第二类边按起点分组
    std::vector<std::vector<std::pair<int, int> > > adj(V + 1);
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        adj[u].push_back(std::make_pair(v, w));
    }

    std::vector<long long> dist(V + 1, INF);
    std::vector<int> distVer(V + 1, 0);
    std::vector<int> doneVer(V + 1, 0);
    int stamp = 0;

    typedef std::pair<long long, int> Node;
    std::priority_queue<Node, std::vector<Node>, std::greater<Node> > pq;

    long long ans = 0;

    for (int x = 1; x <= V; ++x) {
        ++stamp;
        dist[x] = 0;
        distVer[x] = stamp;
        pq.push(Node(0, x));
        while (!pq.empty()) {
            Node cur = pq.top();
            pq.pop();
            long long d = cur.first;
            int v = cur.second;
            if (doneVer[v] == stamp) continue;
            if (distVer[v] != stamp || dist[v] != d) continue;  // 过期条目
            doneVer[v] = stamp;

            ans += d % MOD;
            if (ans >= MOD) ans -= MOD;

            // 第一类边 v -> v/2
            if (v > 1) {
                int p = v >> 1;
                long long nd = d + a[v];
                if (doneVer[p] != stamp && (distVer[p] != stamp || nd < dist[p])) {
                    dist[p] = nd;
                    distVer[p] = stamp;
                    pq.push(Node(nd, p));
                }
            }
            // 第二类边 v -> to
            const std::vector<std::pair<int, int> > &eg = adj[v];
            for (size_t k = 0; k < eg.size(); ++k) {
                int to = eg[k].first;
                long long nd = d + eg[k].second;
                if (doneVer[to] != stamp && (distVer[to] != stamp || nd < dist[to])) {
                    dist[to] = nd;
                    distVer[to] = stamp;
                    pq.push(Node(nd, to));
                }
            }
        }
    }

    printf("%lld\n", ans % MOD);
    return 0;
}
