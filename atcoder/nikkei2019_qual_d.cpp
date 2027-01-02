#include <bits/stdc++.h>
using namespace std;

int main(){
    int N, M;
    if(scanf("%d %d", &N, &M)!=2) return 0;
    int E = N - 1 + M;
    vector<vector<int>> adj(N + 1);
    vector<int> indeg(N + 1, 0);
    vector<pair<int,int>> es(E);
    for(int i = 0; i < E; i++){
        int a, b; scanf("%d %d", &a, &b);
        es[i] = {a, b};
        adj[a].push_back(b);
        indeg[b]++;
    }
    // Kahn topological order
    queue<int> q;
    for(int v = 1; v <= N; v++) if(indeg[v] == 0) q.push(v);
    vector<int> ord; ord.reserve(N);
    while(!q.empty()){
        int v = q.front(); q.pop();
        ord.push_back(v);
        for(int to : adj[v]) if(--indeg[to] == 0) q.push(to);
    }
    vector<int> idx(N + 1, 0);
    for(int i = 0; i < (int)ord.size(); i++) idx[ord[i]] = i;
    // parent of v = in-neighbour appearing latest in the topological order
    vector<int> par(N + 1, 0), best(N + 1, -1);
    for(auto &e : es){
        int a = e.first, b = e.second;
        if(idx[a] > best[b]){ best[b] = idx[a]; par[b] = a; }
    }
    for(int v = 1; v <= N; v++) printf("%d\n", par[v]);
    return 0;
}
