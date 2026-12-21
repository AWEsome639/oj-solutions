#include <bits/stdc++.h>
using namespace std;

const int MAXN = 8005;
const int MAXM = 20005;

int n, m;
unordered_map<string, int> id;
int male[MAXN], female[MAXN];
vector<int> g[MAXN];
int dfn[MAXN], low[MAXN], scc[MAXN], scc_cnt, dfs_clock;
stack<int> st;
bool in_st[MAXN];

void tarjan(int u) {
    dfn[u] = low[u] = ++dfs_clock;
    st.push(u);
    in_st[u] = true;
    for (int v : g[u]) {
        if (!dfn[v]) {
            tarjan(v);
            low[u] = min(low[u], low[v]);
        } else if (in_st[v]) {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (low[u] == dfn[u]) {
        ++scc_cnt;
        while (true) {
            int x = st.top();
            st.pop();
            in_st[x] = false;
            scc[x] = scc_cnt;
            if (x == u) break;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    int tot = 0;
    for (int i = 1; i <= n; ++i) {
        string w, h;
        cin >> w >> h;
        if (!id.count(w)) id[w] = ++tot;
        if (!id.count(h)) id[h] = ++tot;
        female[i] = id[w];
        male[i] = id[h];
    }

    cin >> m;
    for (int i = 0; i < m; ++i) {
        string w, h;
        cin >> w >> h;
        int u = id[w], v = id[h];
        g[u].push_back(v);
    }

    // 建图：女 -> 男（旧情），男 -> 自己的妻子（婚姻）
    for (int i = 1; i <= n; ++i) {
        g[male[i]].push_back(female[i]);
    }

    int N = tot;
    for (int i = 1; i <= N; ++i) {
        if (!dfn[i]) tarjan(i);
    }

    for (int i = 1; i <= n; ++i) {
        if (scc[female[i]] == scc[male[i]]) {
            cout << "Unsafe\n";
        } else {
            cout << "Safe\n";
        }
    }

    return 0;
}
