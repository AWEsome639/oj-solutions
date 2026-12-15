#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<vector<int>> g(n + 1);
    int u, v;
    while (cin >> u >> v) {
        if (u == 0 && v == 0) break;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    int a, b;
    cin >> a >> b;

    if (a == b) {
        cout << "No solution\n";
        return 0;
    }

    vector<int> dfn(n + 1, 0), low(n + 1, 0);
    vector<int> parent(n + 1, 0), nxt(n + 1, 0);
    vector<int> st;
    st.reserve(n);

    int timer = 0;
    dfn[a] = low[a] = ++timer;
    st.push_back(a);

    // Iterative DFS from a, computing dfn and low.
    while (!st.empty()) {
        int x = st.back();
        if (nxt[x] < (int)g[x].size()) {
            int y = g[x][nxt[x]++];
            if (y == parent[x]) continue;

            if (dfn[y] == 0) {
                parent[y] = x;
                dfn[y] = low[y] = ++timer;
                st.push_back(y);
            } else if (dfn[y] < low[x]) {
                low[x] = dfn[y];
            }
        } else {
            st.pop_back();
            int p = parent[x];
            if (p != 0 && low[x] < low[p]) low[p] = low[x];
        }
    }

    if (dfn[b] == 0) {
        cout << "No solution\n";
        return 0;
    }

    int ans = n + 1;
    int cur = b;

    // Walk from b up to the child of a in the DFS tree.
    while (parent[cur] != 0) {
        int p = parent[cur];
        if (p == a) break;
        if (low[cur] >= dfn[p] && p < ans) ans = p;
        cur = p;
    }

    if (ans == n + 1) cout << "No solution\n";
    else cout << ans << '\n';

    return 0;
}
