// P1700 Milk Factory：N 点 N-1 条有向边（底层是树）。找点 i 使「所有其他点都能到达 i」
// 做法：对每个 i 沿反向边 BFS，若可达 N 个点则输出 i（树上至多一个这样的点）
#include <cstdio>
#include <vector>
#include <queue>
using namespace std;
static vector<int> rev_[105];
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n - 1; ++i) {
        int a, b; scanf("%d %d", &a, &b);
        rev_[b].push_back(a);                 // 反向边：b ← a
    }
    for (int i = 1; i <= n; ++i) {
        vector<char> vis(n + 1, 0);
        queue<int> q; q.push(i); vis[i] = 1;
        int c = 1;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (size_t k = 0; k < rev_[u].size(); ++k) {
                int v = rev_[u][k];
                if (!vis[v]) { vis[v] = 1; ++c; q.push(v); }
            }
        }
        if (c == n) { printf("%d\n", i); return 0; }
    }
    printf("-1\n");
    return 0;
}
