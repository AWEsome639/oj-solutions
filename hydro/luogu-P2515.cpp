#include <bits/stdc++.h>
using namespace std;

const int MAXN = 105;
const int MAXM = 505;
const int NEG = -1000000000;

int n, m;
int w[MAXN], v[MAXN], d[MAXN];

vector<int> g[MAXN];

int dfn[MAXN], low[MAXN], stk[MAXN];
bool inStk[MAXN];
int timer_, top_, sccCnt;
int comp[MAXN];

void tarjan(int u) {
    dfn[u] = low[u] = ++timer_;
    stk[top_++] = u;
    inStk[u] = true;
    for (size_t i = 0; i < g[u].size(); ++i) {
        int x = g[u][i];
        if (!dfn[x]) {
            tarjan(x);
            if (low[x] < low[u]) low[u] = low[x];
        } else if (inStk[x]) {
            if (dfn[x] < low[u]) low[u] = dfn[x];
        }
    }
    if (low[u] == dfn[u]) {
        ++sccCnt;
        for (;;) {
            int x = stk[--top_];
            inStk[x] = false;
            comp[x] = sccCnt;
            if (x == u) break;
        }
    }
}

int cw[MAXN], cv[MAXN];
vector<int> tree_[MAXN];
int dp[MAXN][MAXM];

// dp[u][j]: best value in subtree of u with at most j space, u installed.
// Virtual root 0 has weight 0 and value 0.
void solve(int u) {
    for (int j = 0; j <= m; ++j) dp[u][j] = NEG;
    for (int j = cw[u]; j <= m; ++j) dp[u][j] = cv[u];
    for (size_t t = 0; t < tree_[u].size(); ++t) {
        int c = tree_[u][t];
        solve(c);
        for (int j = m; j >= cw[u]; --j) {
            int best = dp[u][j];
            for (int k = 0; k + cw[u] <= j; ++k) {
                if (dp[c][k] == NEG || dp[u][j - k] == NEG) continue;
                int cand = dp[u][j - k] + dp[c][k];
                if (cand > best) best = cand;
            }
            dp[u][j] = best;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    if (!(cin >> n >> m)) return 0;
    for (int i = 1; i <= n; ++i) cin >> w[i];
    for (int i = 1; i <= n; ++i) cin >> v[i];
    for (int i = 1; i <= n; ++i) cin >> d[i];

    if (n == 0) { cout << 0 << "\n"; return 0; }

    // i can be installed only if D[i] is installed
    for (int i = 1; i <= n; ++i)
        if (d[i] != 0) g[i].push_back(d[i]);

    for (int i = 1; i <= n; ++i)
        if (!dfn[i]) tarjan(i);

    // a dependency cycle must be taken as a whole, so merge each SCC
    for (int i = 1; i <= n; ++i) {
        cw[comp[i]] += w[i];
        cv[comp[i]] += v[i];
    }

    int par[MAXN];
    for (int c = 0; c <= sccCnt; ++c) par[c] = -1;
    for (int i = 1; i <= n; ++i) {
        if (d[i] == 0) continue;
        int a = comp[i], b = comp[d[i]];
        if (a != b) par[a] = b;
    }

    for (int c = 1; c <= sccCnt; ++c) {
        if (par[c] == -1) tree_[0].push_back(c);
        else tree_[par[c]].push_back(c);
    }

    cw[0] = 0;
    cv[0] = 0;
    solve(0);
    cout << dp[0][m] << "\n";
    return 0;
}
