#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,M;
    if(scanf("%d %d",&N,&M)!=2) return 0;
    vector<long long> A(N+1);
    for(int i=1;i<=N;i++) scanf("%lld",&A[i]);
    vector<vector<int>> adj(N+1);
    for(int i=0;i<M;i++){
        int u,v; scanf("%d %d",&u,&v);
        adj[u].push_back(v); adj[v].push_back(u);
    }
    vector<long long> cost(N+1,0);
    for(int v=1;v<=N;v++){ long long s=0; for(int u:adj[v]) s+=A[u]; cost[v]=s; }
    vector<char> gone(N+1,0);
    priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<pair<long long,int>>> pq;
    for(int v=1;v<=N;v++) pq.push({cost[v],v});
    long long ans=0;
    while(!pq.empty()){
        auto [c,v]=pq.top(); pq.pop();
        if(gone[v]) continue;
        if(c!=cost[v]) continue;
        ans=max(ans,c);
        gone[v]=1;
        for(int u:adj[v]) if(!gone[u]){ cost[u]-=A[v]; pq.push({cost[u],u}); }
    }
    printf("%lld\n",ans);
    return 0;
}
