#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    string s;
    while ((int)s.size() < 12 * m) {
        char c = getchar();
        if (isdigit((unsigned char)c)) s.push_back(c);
    }
    vector<vector<int>> adj(n);
    for (int e = 0; e < m; ++e) {
        int u = 0, v = 0;
        for (int t = 0; t < 6; ++t) u = u * 10 + (s[e * 12 + t] - '0');
        for (int t = 0; t < 6; ++t) v = v * 10 + (s[e * 12 + 6 + t] - '0');
        if (u == v) continue;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    for (int i = 0; i < n; ++i) {
        sort(adj[i].begin(), adj[i].end());
        adj[i].erase(unique(adj[i].begin(), adj[i].end()), adj[i].end());
    }
    vector<long long> H(n, -1);
    vector<int> it(n, 0), st;
    H[0] = 0;
    st.push_back(0);
    while (!st.empty()) {
        int u = st.back();
        if (it[u] < (int)adj[u].size()) {
            int v = adj[u][it[u]++];
            if (H[v] != -1) continue;
            H[v] = (H[u] * 1000000LL + v) % MOD;
            st.push_back(v);
        } else {
            st.pop_back();
        }
    }
    for (int i = 1; i < n; ++i) {
        if (H[i] == -1) printf("-1\n");
        else printf("%lld\n", H[i]);
    }
    return 0;
}
// Time: O(n + m log d), Memory: O(n + m)
