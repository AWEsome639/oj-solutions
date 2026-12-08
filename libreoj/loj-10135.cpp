// LOJ 10135 「一本通 4.4 练习 2」祖孙询问
// 树上 DFS 序：ancestor(x,y) <=> tin[x] <= tin[y] && tout[y] <= tout[x]，迭代实现避免爆栈。
#include <cstdio>
#include <vector>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> ea(n), eb(n);
    int root = 0, maxLabel = 0;
    for (int i = 0; i < n; i++) {
        int a, b;
        if (scanf("%d %d", &a, &b) != 2) return 0;
        ea[i] = a; eb[i] = b;
        if (a > maxLabel) maxLabel = a;
        if (b > maxLabel) maxLabel = b;
        if (b == -1) root = a;
    }
    vector<vector<int>> g(maxLabel + 1);
    for (int i = 0; i < n; i++) {
        if (eb[i] == -1) continue;
        g[ea[i]].push_back(eb[i]);
        g[eb[i]].push_back(ea[i]);
    }

    vector<int> tin(maxLabel + 1, 0), tout(maxLabel + 1, 0), par(maxLabel + 1, 0);
    vector<int> it(maxLabel + 1, 0), stk;
    int timer = 0;
    if (root > 0) {
        stk.push_back(root);
        tin[root] = ++timer;
        par[root] = 0;
        while (!stk.empty()) {
            int u = stk.back();
            if (it[u] < (int)g[u].size()) {
                int v = g[u][it[u]++];
                if (v == par[u]) continue;
                par[v] = u;
                tin[v] = ++timer;
                stk.push_back(v);
            } else {
                tout[u] = timer;
                stk.pop_back();
            }
        }
    }

    int m;
    if (scanf("%d", &m) != 1) return 0;
    for (int q = 0; q < m; q++) {
        int x, y;
        if (scanf("%d %d", &x, &y) != 2) break;
        bool xIsAnc = (tin[x] && tin[y] && tin[x] <= tin[y] && tout[y] <= tout[x]);
        bool yIsAnc = (tin[x] && tin[y] && tin[y] <= tin[x] && tout[x] <= tout[y]);
        if (xIsAnc) printf("1\n");
        else if (yIsAnc) printf("2\n");
        else printf("0\n");
    }
    return 0;
}
