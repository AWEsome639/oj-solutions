// LOJ 10094 「一本通 3.5 练习 2」消息的传递
// 缩点后入度为 0 的 SCC 个数即为最少初始传递人数
#include <cstdio>
#include <vector>
using namespace std;

static const int MAXN = 1005;
int n;
vector<int> g[MAXN];
int dfn[MAXN], low[MAXN], stk[MAXN], top_, timer_;
int comp[MAXN], cc;
bool instk[MAXN];

static void tarjan(int u) {
    dfn[u] = low[u] = ++timer_;
    stk[top_++] = u;
    instk[u] = true;
    for (int v : g[u]) {
        if (!dfn[v]) {
            tarjan(v);
            if (low[v] < low[u]) low[u] = low[v];
        } else if (instk[v]) {
            if (dfn[v] < low[u]) low[u] = dfn[v];
        }
    }
    if (low[u] == dfn[u]) {
        cc++;
        while (true) {
            int w = stk[--top_];
            instk[w] = false;
            comp[w] = cc;
            if (w == u) break;
        }
    }
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            int x;
            if (scanf("%d", &x) != 1) return 0;
            if (x && i != j) g[i].push_back(j);
        }
    }
    for (int i = 1; i <= n; i++)
        if (!dfn[i]) tarjan(i);

    vector<char> hasIn(cc + 1, 0);
    for (int u = 1; u <= n; u++)
        for (int v : g[u])
            if (comp[u] != comp[v]) hasIn[comp[v]] = 1;

    int ans = 0;
    for (int c = 1; c <= cc; c++)
        if (!hasIn[c]) ans++;
    printf("%d\n", ans);
    return 0;
}
