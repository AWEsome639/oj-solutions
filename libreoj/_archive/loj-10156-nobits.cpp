// LOJ 10156 「一本通 5.2 例 4」战略游戏（树形 DP：树的最小点覆盖）
// 士兵放在点上可瞭望所有相邻边 => 每条边至少一个端点有兵。
// dp[u][1] = 1 + sum min(dp[v][0], dp[v][1]);  dp[u][0] = sum dp[v][1].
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

const int MAXN = 1505;
const int INF = 0x3f3f3f3f;
vector<int> g[MAXN];
int dp[MAXN][2];
int N;

void dfs(int u, int fa) {
    dp[u][1] = 1;
    dp[u][0] = 0;
    for (int v : g[u]) {
        if (v == fa) continue;
        dfs(v, u);
        dp[u][1] += min(dp[v][0], dp[v][1]);
        dp[u][0] += dp[v][1];
    }
}

int main() {
    if (scanf("%d", &N) != 1) return 0;
    for (int t = 0; t < N; t++) {
        int i, k;
        scanf("%d %d", &i, &k);
        for (int j = 0; j < k; j++) {
            int r;
            scanf("%d", &r);
            g[i].push_back(r);
            g[r].push_back(i);
        }
    }
    dfs(0, -1);
    printf("%d\n", min(dp[0][0], dp[0][1]));
    return 0;
}
