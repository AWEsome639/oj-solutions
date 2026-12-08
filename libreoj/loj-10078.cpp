// LOJ-10078 「一本通 3.2 练习 4」新年好 (CQOI2005)
// 家 1 号站，5 个亲戚在 a..e。求从家出发访问全部 5 人的最短总时间（顺序任意）。
// 做法：以 {家, 5 个亲戚} 共 6 个源点各跑一次 Dijkstra，得到 6x6 两点间最短路，
//       再枚举 5! 个访问顺序取最小。
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <queue>
#include <utility>
#include <vector>
using namespace std;
// 哨兵 INF 取 0x3f3f...（4.55e18），可用 memset 0x3f 一次性填充；最长真值 < 2.6e7，不会溢出
const long long INF = 0x3f3f3f3f3f3f3f3fLL;
int n, m;
vector<pair<int,int>> g[50005];
int rel[5];
int src[6];              // src[0]=1(家), src[1..5]=亲戚
long long d[6][50005];
void dijkstra(int s, long long *dist) {
    memset(dist, 0x3f, sizeof(long long) * (size_t)(n + 1));
    priority_queue<pair<long long,int>, vector<pair<long long,int>>,
                   greater<pair<long long,int>>> pq;
    dist[s] = 0; pq.push(make_pair(0LL, s));
    while (!pq.empty()) {
        long long du = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if (du != dist[u]) continue;
        for (auto &e : g[u]) {
            int v = e.first, w = e.second;
            if (dist[v] > du + w) { dist[v] = du + w; pq.push({dist[v], v}); }
        }
    }
}
int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < 5; i++) scanf("%d", &rel[i]);
    for (int i = 0; i < m; i++) {
        int x, y, t; scanf("%d %d %d", &x, &y, &t);
        g[x].push_back({y, t}); g[y].push_back({x, t});
    }
    src[0] = 1;
    for (int i = 0; i < 5; i++) src[i + 1] = rel[i];
    for (int i = 0; i < 6; i++) dijkstra(src[i], d[i]);
    // d[i][src[j]] = 从 src[i] 到 src[j] 的最短路
    int ord[5] = {0, 1, 2, 3, 4};
    long long best = INF;
    do {
        long long cur = d[0][src[ord[0] + 1]];
        if (cur < INF) {
            for (int i = 1; i < 5; i++) {
                long long w = d[ord[i - 1] + 1][src[ord[i] + 1]];
                if (w >= INF) { cur = INF; break; }
                cur += w;
            }
        }
        if (cur < best) best = cur;
    } while (next_permutation(ord, ord + 5));
    printf("%lld\n", best >= INF ? -1 : best);
    return 0;
}
