#include <bits/stdc++.h>
// Problem: [HAOI2006] 受欢迎的牛
// Solution: Tarjan's SCC + Condensation DAG

using namespace std;

const int MAXN = 10005;
const int MAXM = 50005;

vector<int> G[MAXN];
int n, m;

// Tarjan's algorithm variables
int dfn[MAXN], low[MAXN], stk[MAXN], ins[MAXN], sccno[MAXN], scc_cnt, idx, top;
int scc_sz[MAXN];

void tarjan(int u) {
    dfn[u] = low[u] = ++idx;
    stk[++top] = u;
    ins[u] = 1;
    for (int v : G[u]) {
        if (!dfn[v]) {
            tarjan(v);
            low[u] = min(low[u], low[v]);
        } else if (ins[v]) {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (dfn[u] == low[u]) {
        ++scc_cnt;
        int x;
        do {
            x = stk[top--];
            ins[x] = 0;
            sccno[x] = scc_cnt;
            scc_sz[scc_cnt]++;
        } while (x != u);
    }
}

int outdeg[MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n >> m;
    for (int i = 0; i < m; ++i) {
        int a, b;
        cin >> a >> b;
        G[a].push_back(b);
    }

    // Tarjan's SCC
    for (int i = 1; i <= n; ++i) {
        if (!dfn[i]) tarjan(i);
    }

    // Build condensation graph and count out-degrees
    for (int u = 1; u <= n; ++u) {
        for (int v : G[u]) {
            if (sccno[u] != sccno[v]) {
                outdeg[sccno[u]]++;
            }
        }
    }

    // Find SCCs with out-degree 0
    int cnt = 0, ans = 0;
    for (int i = 1; i <= scc_cnt; ++i) {
        if (outdeg[i] == 0) {
            cnt++;
            ans = scc_sz[i];
        }
    }

    // If only one SCC has out-degree 0, all its nodes are the answer
    // Otherwise, answer is 0
    cout << (cnt == 1 ? ans : 0) << '\n';

    return 0;
}
