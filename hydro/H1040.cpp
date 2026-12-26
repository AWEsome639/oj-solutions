#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<vector<int> > adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> depth(n + 1, 0), order;
    order.reserve(n);
    auto buildDepth = [&](int root) {
        order.clear();
        vector<int> par(n + 1, 0);
        vector<int> st;
        st.reserve(n);
        st.push_back(root);
        depth[root] = 0;
        par[root] = -1;
        while (!st.empty()) {
            int u = st.back(); st.pop_back();
            order.push_back(u);
            for (size_t i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i];
                if (v == par[u]) continue;
                par[v] = u;
                depth[v] = depth[u] + 1;
                st.push_back(v);
            }
        }
        sort(order.begin(), order.end(), [&](int a, int b) {
            if (depth[a] != depth[b]) return depth[a] > depth[b];
            return a < b;
        });
    };
    auto queryPrefix = [&](int mid) -> int {
        string s;
        char buf[16];
        int len = snprintf(buf, sizeof(buf), "%d", mid);
        s.append(buf, len);
        for (int i = 0; i < mid; i++) {
            s.push_back(' ');
            len = snprintf(buf, sizeof(buf), "%d", order[i]);
            s.append(buf, len);
        }
        s.push_back('\n');
        fwrite(s.data(), 1, s.size(), stdout);
        fflush(stdout);
        int c;
        if (scanf("%d", &c) != 1) exit(0);
        return c;
    };
    auto findFirstOnChain = [&]() -> int {
        int l = 1, r = n, ans = n;
        while (l <= r) {
            int mid = (l + r) >> 1;
            int c = queryPrefix(mid);
            if (c > 0) { ans = mid; r = mid - 1; }
            else l = mid + 1;
        }
        return order[ans - 1];
    };
    buildDepth(1);
    int u = findFirstOnChain();
    buildDepth(u);
    int v = findFirstOnChain();
    printf("! %d %d\n", u, v);
    fflush(stdout);
    return 0;
}
