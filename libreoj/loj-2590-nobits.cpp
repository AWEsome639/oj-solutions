// LOJ-2590 「NOIP2009」最优贸易
// 从 1 号城市走到 n 号城市，途中最多买卖一次（同一城市可重复经过），求最大差价。
// 做法：两次 SPFA 松弛——
//   low[v]  = 从 1 到 v 的任意路径上出现过的最低价格（正向边，min 松弛）；
//   high[v] = 从 v 出发沿正向边能到达的任意城市中的最高价格（用反向边，max 松弛）；
//   答案 = max_v (high[v] - low[v])，只取从 1 可达的 v。
#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <set>
#include <queue>
#include <iostream>
using namespace std;
int n, m;
vector<int> fg[100005], rg[100005];
int price_[100005], lowv[100005], highv[100005];
int que[4000005];
int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; i++) scanf("%d", &price_[i]);
    for (int i = 0; i < m; i++) {
        int x, y, z; scanf("%d %d %d", &x, &y, &z);
        fg[x].push_back(y); rg[y].push_back(x);
        if (z == 2) { fg[y].push_back(x); rg[x].push_back(y); }
    }
    // low: 正向
    for (int i = 1; i <= n; i++) lowv[i] = INT_MAX;
    int head = 0, tail = 0;
    lowv[1] = price_[1]; que[tail++] = 1;
    vector<char> inq(n + 1, 0); inq[1] = 1;
    while (head < tail) {
        int u = que[head++]; inq[u] = 0;
        for (int v : fg[u]) {
            int nv = min(lowv[u], price_[v]);
            if (nv < lowv[v]) {
                lowv[v] = nv;
                if (!inq[v]) { inq[v] = 1; que[tail++] = v; }
            }
        }
    }
    // high: 反向（从 n 出发，沿反向边可到 v 说明 v 能沿正向边到 n，价格取路径最大）
    for (int i = 1; i <= n; i++) highv[i] = -1;
    fill(inq.begin(), inq.end(), 0);
    head = tail = 0;
    highv[n] = price_[n]; que[tail++] = n; inq[n] = 1;
    while (head < tail) {
        int u = que[head++]; inq[u] = 0;
        for (int v : rg[u]) {                 // v -> u 为正边，故 u 可达，v 可达 u
            int nv = max(highv[u], price_[v]);
            if (nv > highv[v]) {
                highv[v] = nv;
                if (!inq[v]) { inq[v] = 1; que[tail++] = v; }
            }
        }
    }
    int ans = 0;
    for (int v = 1; v <= n; v++) {
        if (lowv[v] == INT_MAX || highv[v] < 0) continue;
        ans = max(ans, highv[v] - lowv[v]);
    }
    printf("%d\n", ans);
    return 0;
}
