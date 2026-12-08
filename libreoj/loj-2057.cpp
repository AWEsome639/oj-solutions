// loj-2057 「TJOI / HEOI2016」游戏
// 题意：n*m 网格，'*' 空地可放炸弹，'x' 软石头（威力可穿透但不能放），
//       '#' 硬石头（威力不可穿透）。炸弹能炸到同行同列直到被 '#' 挡住，
//       求最多能放多少炸弹使任意两个不互相炸到。
// 做法：
//   把每行被 '#' 分隔出的连续 '*' 段称为“行段”，二维同列同理称为“列段”。
//   两个炸弹互相炸到 <=> 在同一行段或同一列段。
//   每个 '*' 格子 = 行段与列段之间的一条边；选炸弹 = 在二分图上选边，
//   要求任意两条边无公共端点 => 最大匹配。
// 复杂度 O(V*E)，网格最大 50*50。
#include <cstdio>
#include <vector>
#include <cstring>
using namespace std;

int n, m;
char g[55][55];
int hId[55][55], vId[55][55];
int hcnt, vcnt;

vector<int> adj[2505];
int matchR[2505];
char vis[2505];

bool dfs(int u) {
    for (size_t k = 0; k < adj[u].size(); k++) {
        int v = adj[u][k];
        if (vis[v]) continue;
        vis[v] = 1;
        if (matchR[v] == 0 || dfs(matchR[v])) {
            matchR[v] = u;
            return true;
        }
    }
    return false;
}

int main() {
    scanf("%d %d", &n, &m);
    for (int i = 0; i < n; i++) scanf("%s", g[i]);
    hcnt = vcnt = 0;
    // 行段编号
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (g[i][j] == '#') continue;
            if (j == 0 || g[i][j - 1] == '#') hcnt++;
            hId[i][j] = hcnt;
        }
    }
    // 列段编号
    for (int j = 0; j < m; j++) {
        for (int i = 0; i < n; i++) {
            if (g[i][j] == '#') continue;
            if (i == 0 || g[i - 1][j] == '#') vcnt++;
            vId[i][j] = vcnt;
        }
    }
    // 每个 '*' 格子建一条边
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (g[i][j] == '*') adj[hId[i][j]].push_back(vId[i][j]);
    int ans = 0;
    for (int u = 1; u <= hcnt; u++) {
        memset(vis, 0, sizeof(char) * (vcnt + 1));
        if (dfs(u)) ans++;
    }
    printf("%d\n", ans);
    return 0;
}
