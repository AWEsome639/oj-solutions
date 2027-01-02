#include <bits/stdc++.h>
using namespace std;
int main(){
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    vector<vector<int> > elem(M + 1);
    vector<int> off(N + 1, 0), sz(N + 1), store;
    store.reserve(500000);
    for (int i = 0; i < N; i++){
        int a; scanf("%d", &a);
        off[i] = (int)store.size(); sz[i] = a;
        for (int j = 0; j < a; j++){ int v; scanf("%d", &v); store.push_back(v); elem[v].push_back(i); }
    }
    vector<int> dist(N, -1), q; q.reserve(N);
    vector<char> ve(M + 1, 0);
    for (int i = 0; i < N; i++){
        int s1 = (int)elem[1].size();
        for (int k = 0; k < s1; k++){}
    }
    for (size_t k = 0; k < elem[1].size(); k++){ int s = elem[1][k]; if (dist[s] == -1){ dist[s] = 1; q.push_back(s); } }
    for (size_t h = 0; h < q.size(); h++){
        int s = q[h];
        int o = off[s], n = sz[s];
        for (int j = 0; j < n; j++){
            int v = store[o + j];
            if (ve[v]) continue;
            ve[v] = 1;
            for (size_t u = 0; u < elem[v].size(); u++){
                int nx = elem[v][u];
                if (dist[nx] == -1){ dist[nx] = dist[s] + 1; q.push_back(nx); }
            }
        }
    }
    int ans = 1 << 30;
    for (size_t k = 0; k < elem[M].size(); k++){ int s = elem[M][k]; if (dist[s] > 0 && dist[s] - 1 < ans) ans = dist[s] - 1; }
    if (ans == (1 << 30)) ans = -1;
    printf("%d\n", ans);
    return 0;
}
