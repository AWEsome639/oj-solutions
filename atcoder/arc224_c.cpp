#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int N, M;
        scanf("%d %d", &N, &M);
        vector<vector<int>> adj(N + 1);
        for (int i = 0; i < M; i++) {
            int u, v;
            scanf("%d %d", &u, &v);
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        vector<int> dep(N + 1, -1), it(N + 1, 0), st;
        dep[1] = 0;
        st.push_back(1);
        while (!st.empty()) {
            int v = st.back();
            if (it[v] == (int)adj[v].size()) { st.pop_back(); continue; }
            int u = adj[v][it[v]++];
            if (dep[u] == -1) { dep[u] = dep[v] + 1; st.push_back(u); }
        }
        for (int i = 1; i <= N; i++) {
            if (i > 1) printf(" ");
            printf("%d", dep[i]);
        }
        printf("\n");
    }
    return 0;
}
