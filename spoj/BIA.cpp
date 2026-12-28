#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    for (int tc = 0; tc < 10; ++tc) {
        int n, m;
        if (!(cin >> n >> m)) break;
        vector<vector<int>> g(n + 1), rg(n + 1);
        for (int i = 0; i < m; ++i) {
            int a, b;
            cin >> a >> b;
            g[a].push_back(b);
            rg[b].push_back(a);
        }

        // iterative DFS from root 1, numbering 1..T
        vector<int> dfn(n + 1, 0), rev(n + 1, 0), par(n + 1, 0), it(n + 1, 0);
        int T = 0;
        vector<int> st;
        st.reserve(n);
        dfn[1] = ++T; rev[T] = 1; par[1] = 0;
        st.push_back(1);
        while (!st.empty()) {
            int u = st.back();
            if (it[u] < (int)g[u].size()) {
                int v = g[u][it[u]++];
                if (!dfn[v]) {
                    dfn[v] = ++T;
                    rev[T] = v;
                    par[T] = dfn[u];
                    st.push_back(v);
                }
            } else {
                st.pop_back();
            }
        }

        vector<int> sdom(T + 1), dom(T + 1), dsu(T + 1), label(T + 1);
        vector<vector<int>> bucket(T + 1);
        for (int i = 1; i <= T; ++i) {
            sdom[i] = label[i] = dsu[i] = i;
            dom[i] = 0;
        }

        function<int(int, int)> find = [&](int u, int x) -> int {
            if (u == dsu[u]) return x ? -1 : u;
            int v = find(dsu[u], x + 1);
            if (v < 0) return u;
            if (sdom[label[dsu[u]]] < sdom[label[u]])
                label[u] = label[dsu[u]];
            dsu[u] = v;
            return x ? v : label[u];
        };

        for (int i = T; i >= 2; --i) {
            int w = rev[i];
            for (int pv : rg[w]) {
                if (!dfn[pv]) continue;
                int v = dfn[pv];
                int u = find(v, 0);
                if (sdom[u] < sdom[i]) sdom[i] = sdom[u];
            }
            bucket[sdom[i]].push_back(i);
            int p = par[i];
            dsu[i] = p; // link(p, i)
            for (int v : bucket[p]) {
                int u = find(v, 0);
                if (sdom[u] < sdom[v]) dom[v] = u;
                else dom[v] = p;
            }
            bucket[p].clear();
        }
        for (int i = 2; i <= T; ++i) {
            if (dom[i] != sdom[i]) dom[i] = dom[dom[i]];
        }
        dom[1] = 0;

        vector<int> childCnt(T + 1, 0);
        for (int i = 2; i <= T; ++i) {
            if (dom[i] != 0) childCnt[dom[i]]++;
        }
        vector<int> ans;
        ans.push_back(1);
        for (int i = 2; i <= T; ++i) {
            if (childCnt[i] > 0) ans.push_back(rev[i]);
        }
        sort(ans.begin(), ans.end());
        cout << ans.size() << "\n";
        for (size_t i = 0; i < ans.size(); ++i) {
            if (i) cout << ' ';
            cout << ans[i];
        }
        cout << "\n";
    }
    return 0;
}
