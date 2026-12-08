// LibreOJ #10101 「一本通 3.6 练习 2」嗅探器（原题 ZJOI 2004）
// 题意：在无向图中找一个不同于 a、b 的顶点 v，使删去 v 后 a 与 b 不连通；
//       多解取编号最小，无解输出 No solution。
//
// 判定（以 a 为根做 Tarjan）：
//   设 DFS 树中 c 是 v 的、子树包含 b 的那个孩子。则
//       v（v != a, v != b）删去后能断开 a 与 b  <=>  low[c] >= dfn[v].
//   证明：
//   (=>) 若 low[c] < dfn[v]，则子树 c 有返祖边 (x,y) 连到 v 的严格祖先 y。
//        路径 a --树--> y --该边--> x --树--> c --树--> b 不经过 v，矛盾。
//   (<=) low[c] >= dfn[v] 说明子树 c 到 v 的严格祖先没有边；无向图 DFS 中
//        非树边只连祖先-后代，故离开子树 c 的边只剩树边 (v,c)（以及连向 v
//        自身的返祖边，但 v 被删掉后同样无效）。于是任何 a->b 路径必过 v。
//   又：若 v 不是 b 的祖先，树路径 a->b 本身就绕开 v，故只检查祖先。
//   根 a 不能作答案（是中心）；b 亦不能（是中心）。
//
// 复杂度 O(n + m)，n <= 100，递归深度 <= n。
#include <bits/stdc++.h>
using namespace std;

int n, a, b;
vector<vector<int> > g;
vector<int> dfn, low, subB;  // subB[u]：子树 u 是否含 b
int timer_, ans;

void dfs(int u) {
    dfn[u] = low[u] = ++timer_;
    subB[u] = (u == b);
    for (size_t k = 0; k < g[u].size(); ++k) {
        int v = g[u][k];
        if (!dfn[v]) {
            dfs(v);
            low[u] = min(low[u], low[v]);
            if (subB[v]) {
                subB[u] = 1;  // b 在 v 这棵子树里，v 就是通往 b 的孩子
                if (u != a && u != b && low[v] >= dfn[u]) {
                    if (ans == -1 || u < ans) ans = u;
                }
            }
        } else {
            low[u] = min(low[u], dfn[v]);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    if (!(cin >> n)) return 0;
    if (n < 1) {  // 非法规模，按无解处理
        cout << "No solution\n";
        return 0;
    }
    g.assign(n + 1, vector<int>());
    int i, j;
    while (cin >> i >> j) {
        if (i == 0 && j == 0) break;
        if (i < 1 || i > n || j < 1 || j > n) continue;  // 越界边忽略
        if (i == j) continue;                            // 自环不影响连通/割点
        g[i].push_back(j);
        g[j].push_back(i);
    }
    if (!(cin >> a >> b)) return 0;

    dfn.assign(n + 1, 0);
    low.assign(n + 1, 0);
    subB.assign(n + 1, 0);
    timer_ = 0;
    ans = -1;
    if (a >= 1 && a <= n) dfs(a);

    if (b < 1 || b > n || dfn[b] == 0) {
        cout << "No solution\n";  // a、b 不连通（含 a 越界）
        return 0;
    }
    if (ans == -1) cout << "No solution\n";
    else cout << ans << "\n";
    return 0;
}
