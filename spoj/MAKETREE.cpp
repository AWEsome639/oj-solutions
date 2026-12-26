#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,K;
    if(scanf("%d %d",&N,&K)!=2) return 0;
    vector<vector<int>> adj(N+1);
    vector<int> indeg(N+1,0);
    for(int i=1;i<=K;i++){
        int W; scanf("%d",&W);
        for(int j=0;j<W;j++){
            int v; scanf("%d",&v);
            adj[i].push_back(v);
            indeg[v]++;
        }
    }
    queue<int> q;
    for(int i=1;i<=N;i++) if(indeg[i]==0) q.push(i);
    vector<int> ord; ord.reserve(N);
    while(!q.empty()){
        int u=q.front(); q.pop();
        ord.push_back(u);
        for(int v: adj[u]){
            if(--indeg[v]==0) q.push(v);
        }
    }
    vector<int> par(N+1,0);
    if(!ord.empty()){
        par[ord[0]]=0;
        for(int i=1;i<(int)ord.size();i++) par[ord[i]]=ord[i-1];
    }
    for(int i=1;i<=N;i++) printf("%d%c", par[i], i==N?'\n':' ');
    return 0;
}
