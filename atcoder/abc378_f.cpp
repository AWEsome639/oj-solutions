#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if (scanf("%d", &N) != 1) return 0;
    vector<int> eu(N - 1), ev(N - 1);
    vector<int> deg(N + 1, 0);
    for (int i = 0; i < N - 1; i++){
        scanf("%d %d", &eu[i], &ev[i]);
        deg[eu[i]]++; deg[ev[i]]++;
    }
    vector<vector<int> > adj(N + 1);
    for (int i = 0; i < N - 1; i++){
        int a = eu[i], b = ev[i];
        if (deg[a] == 3 && deg[b] == 3){ adj[a].push_back(b); adj[b].push_back(a); }
    }
    vector<int> comp(N + 1, -1);
    int nc = 0;
    for (int i = 1; i <= N; i++){
        if (deg[i] != 3 || comp[i] != -1) continue;
        comp[i] = nc;
        vector<int> st; st.push_back(i);
        while (!st.empty()){
            int v = st.back(); st.pop_back();
            for (size_t t = 0; t < adj[v].size(); t++){
                int w = adj[v][t];
                if (comp[w] == -1){ comp[w] = nc; st.push_back(w); }
            }
        }
        nc++;
    }
    // neighbors of each vertex, needed for deg-2 vertices
    vector<vector<int> > nb(N + 1);
    for (int i = 0; i < N - 1; i++){
        nb[eu[i]].push_back(ev[i]);
        nb[ev[i]].push_back(eu[i]);
    }
    vector<long long> cnt(nc, 0);
    for (int u = 1; u <= N; u++){
        if (deg[u] != 2) continue;
        int c1 = -1, c2 = -1;
        for (size_t t = 0; t < nb[u].size(); t++){
            int w = nb[u][t];
            if (deg[w] != 3) continue;
            if (c1 == -1) c1 = comp[w];
            else if (comp[w] != c1) c2 = comp[w];
        }
        if (c1 != -1) cnt[c1]++;
        if (c2 != -1) cnt[c2]++;
    }
    long long ans = 0;
    for (int c = 0; c < nc; c++) ans += cnt[c] * (cnt[c] - 1) / 2;
    printf("%lld\n", ans);
    return 0;
}
