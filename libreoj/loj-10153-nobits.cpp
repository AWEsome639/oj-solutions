// LOJ 10153 「一本通 5.2 例 1」二叉苹果树（树形背包）
// 以 1 为根，dp[u][j] = u 的子树中保留 j 条边能留下的最多苹果。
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

const int MAXN = 105;
vector<pair<int, int>> g[MAXN];
int dp[MAXN][MAXN];   // dp[u][j]
int sz[MAXN];
int N, Q;

void dfs(int u, int fa) {
    sz[u] = 0;
    for (int j = 1; j <= Q; j++) dp[u][j] = -1;   // -1 表示不可达
    dp[u][0] = 0;
    for (auto &e : g[u]) {
        int v = e.first, w = e.second;
        if (v == fa) continue;
        dfs(v, u);
        int cur = sz[u];
        for (int j = min(Q, cur + sz[v] + 1); j >= 1; j--) {
            for (int k = 0; k <= min(sz[v], j - 1); k++) {
                if (dp[u][j - 1 - k] < 0 || dp[v][k] < 0) continue;
                dp[u][j] = max(dp[u][j], dp[u][j - 1 - k] + dp[v][k] + w);
            }
        }
        sz[u] = min(Q, cur + sz[v] + 1);
    }
}

int main() {
    scanf("%d %d", &N, &Q);
    for (int i = 1; i < N; i++) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    if (Q > N - 1) Q = N - 1;   // 树只有 N-1 条边
    dfs(1, 0);
    printf("%d\n", dp[1][Q] < 0 ? 0 : dp[1][Q]);
    return 0;
}
