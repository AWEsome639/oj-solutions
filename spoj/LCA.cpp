#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int tc = 1; tc <= T; tc++) {
        int N;
        scanf("%d", &N);
        vector<vector<int> > ch(N + 1);
        vector<int> par(N + 1, 0), dep(N + 1, 0);
        for (int i = 1; i <= N; i++) {
            int M;
            scanf("%d", &M);
            for (int j = 0; j < M; j++) {
                int c;
                scanf("%d", &c);
                ch[i].push_back(c);
                par[c] = i;
            }
        }
        int root = 1;
        for (int i = 1; i <= N; i++) if (par[i] == 0) { root = i; break; }
        vector<int> st;
        st.push_back(root);
        dep[root] = 0;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            for (size_t k = 0; k < ch[u].size(); k++) {
                int v = ch[u][k];
                dep[v] = dep[u] + 1;
                st.push_back(v);
            }
        }
        int Q;
        scanf("%d", &Q);
        printf("Case %d:\n", tc);
        while (Q--) {
            int v, w;
            scanf("%d %d", &v, &w);
            while (dep[v] > dep[w]) v = par[v];
            while (dep[w] > dep[v]) w = par[w];
            while (v != w) { v = par[v]; w = par[w]; }
            printf("%d\n", v);
        }
    }
    return 0;
}
