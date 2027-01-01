#include <bits/stdc++.h>
using namespace std;

const int MAXN = 105;

int N, E, M;
vector<int> adj[MAXN];
vector<tuple<int, int, int> > edges;
int d[MAXN];

int disc[MAXN], low[MAXN], stk[MAXN], comp[MAXN];
bool inStk[MAXN];
int timer, top, compCnt;

void tarjan(int u) {
    disc[u] = low[u] = ++timer;
    stk[top++] = u;
    inStk[u] = true;
    for (int v : adj[u]) {
        if (disc[v] == 0) {
            tarjan(v);
            low[u] = min(low[u], low[v]);
        } else if (inStk[v]) {
            low[u] = min(low[u], disc[v]);
        }
    }
    if (low[u] == disc[u]) {
        while (true) {
            int x = stk[--top];
            inStk[x] = false;
            comp[x] = compCnt;
            if (x == u) break;
        }
        compCnt++;
    }
}

int main() {
    int T;
    scanf("%d", &T);
    for (int tc = 1; tc <= T; tc++) {
        scanf("%d %d %d", &N, &E, &M);
        for (int i = 1; i <= N; i++) {
            scanf("%d", &d[i]);
            adj[i].clear();
            disc[i] = low[i] = comp[i] = 0;
            inStk[i] = false;
        }
        edges.clear();
        timer = 0; top = 0; compCnt = 0;

        for (int i = 0; i < E; i++) {
            int u, v, w;
            scanf("%d %d %d", &u, &v, &w);
            adj[u].push_back(v);
            edges.push_back(make_tuple(u, v, w));
        }

        for (int i = 1; i <= N; i++) {
            if (disc[i] == 0) tarjan(i);
        }

        vector<long long> val(compCnt, 0), cost(compCnt, 0);
        for (int i = 1; i <= N; i++) val[comp[i]] += d[i];
        for (size_t i = 0; i < edges.size(); i++) {
            int u = get<0>(edges[i]), v = get<1>(edges[i]), w = get<2>(edges[i]);
            if (comp[u] == comp[v]) cost[comp[u]] += w;
        }

        vector<int> dp(M + 1, 0);
        for (int c = 0; c < compCnt; c++) {
            if (val[c] <= 0) continue;
            if (cost[c] > M) continue;
            int cst = (int)cost[c], vv = (int)val[c];
            for (int j = M; j >= cst; j--) {
                dp[j] = max(dp[j], dp[j - cst] + vv);
            }
        }

        printf("Case %d: %d\n", tc, dp[M]);
    }
    return 0;
}
