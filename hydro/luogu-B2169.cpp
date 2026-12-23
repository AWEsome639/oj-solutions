#include <bits/stdc++.h>
// ASCII only comments

using namespace std;

const int MAXN = 500005;

vector<int> adj[MAXN];
vector<int> res;
bool vis[MAXN];

// Iterative DFS to get lex smallest DFS order (sorted adjacency)
void dfs(int root) {
    vector<int> parent(MAXN, 0);
    vector<int> st;
    st.reserve(1000);
    st.push_back(root);
    parent[root] = -1;
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        res.push_back(u);
        for (int i = (int)adj[u].size() - 1; i >= 0; --i) {
            int v = adj[u][i];
            if (v == parent[u]) continue;
            parent[v] = u;
            st.push_back(v);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    // Read edges and build adjacency list
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    // Sort adjacency lists to ensure lex smallest order
    for (int i = 1; i <= n; ++i) {
        sort(adj[i].begin(), adj[i].end());
    }
    // Start DFS from root node 1
    dfs(1);
    // Output result
    for (int i = 0; i < (int)res.size(); ++i) {
        if (i) cout << ' ';
        cout << res[i];
    }
    cout << '\n';
    return 0;
}
