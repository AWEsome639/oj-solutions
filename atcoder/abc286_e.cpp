#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if(!(cin >> N)) return 0;
    vector<long long> A(N);
    for(int i = 0; i < N; i++) cin >> A[i];
    vector<string> S(N);
    for(int i = 0; i < N; i++) cin >> S[i];
    vector<vector<int>> dist(N, vector<int>(N, -1));
    vector<vector<long long>> val(N, vector<long long>(N, 0));
    vector<int> order;
    order.reserve(N);
    for(int s = 0; s < N; s++){
        // BFS: shortest flight counts, then maximise souvenir sum along shortest paths
        fill(dist[s].begin(), dist[s].end(), -1);
        dist[s][s] = 0;
        val[s][s] = A[s];
        queue<int> q;
        q.push(s);
        while(!q.empty()){
            int u = q.front(); q.pop();
            int du = dist[s][u];
            for(int v = 0; v < N; v++){
                if(S[u][v] != 'Y') continue;
                if(dist[s][v] == -1){
                    dist[s][v] = du + 1;
                    val[s][v] = val[s][u] + A[v];
                    q.push(v);
                } else if(dist[s][v] == du + 1){
                    long long cand = val[s][u] + A[v];
                    if(cand > val[s][v]) val[s][v] = cand;
                }
            }
        }
    }
    int Q; cin >> Q;
    while(Q--){
        int u, v; cin >> u >> v; --u; --v;
        if(dist[u][v] == -1) cout << "Impossible\n";
        else cout << dist[u][v] << ' ' << val[u][v] << '\n';
    }
    return 0;
}
