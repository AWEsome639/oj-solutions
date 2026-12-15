#include <bits/stdc++.h>
using namespace std;

// Count strongly connected components (SCCs) with more than one vertex.
// Algorithm: Tarjan with a single stack, O(n + m).

int n, m;
vector<vector<int> > g;
vector<int> dfn, low, stk;
vector<char> inStack;
int timerCnt = 0;
int answer = 0;

void tarjan(int u) {
    dfn[u] = low[u] = ++timerCnt;
    stk.push_back(u);
    inStack[u] = 1;
    for (size_t i = 0; i < g[u].size(); ++i) {
        int v = g[u][i];
        if (dfn[v] == 0) {
            tarjan(v);
            if (low[v] < low[u]) low[u] = low[v];
        } else if (inStack[v]) {
            if (dfn[v] < low[u]) low[u] = dfn[v];
        }
    }
    if (low[u] == dfn[u]) {
        int cnt = 0;
        while (true) {
            int w = stk.back();
            stk.pop_back();
            inStack[w] = 0;
            ++cnt;
            if (w == u) break;
        }
        if (cnt > 1) ++answer;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (!(cin >> n >> m)) return 0;

    g.assign(n + 1, vector<int>());
    dfn.assign(n + 1, 0);
    low.assign(n + 1, 0);
    inStack.assign(n + 1, 0);
    stk.reserve(n);

    for (int i = 0; i < m; ++i) {
        int a, b;
        cin >> a >> b;
        if (a >= 1 && a <= n && b >= 1 && b <= n) g[a].push_back(b);
    }

    for (int i = 1; i <= n; ++i) {
        if (dfn[i] == 0) tarjan(i);
    }

    cout << answer << "\n";
    return 0;
}
