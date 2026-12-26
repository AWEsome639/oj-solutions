#include <bits/stdc++.h>
using namespace std;
static pair<int,int> farthest(int start, const vector<vector<int>>& adj){
    int n=adj.size();
    vector<int> dist(n,-1);
    queue<int> q;
    dist[start]=0; q.push(start);
    int best=start;
    while(!q.empty()){
        int u=q.front(); q.pop();
        if(dist[u]>dist[best]) best=u;
        for(int v: adj[u]) if(dist[v]==-1){
            dist[v]=dist[u]+1; q.push(v);
        }
    }
    return {best, dist[best]};
}
int main(){
    int c;
    if(scanf("%d",&c)!=1) return 0;
    while(c--){
        int n; scanf("%d",&n);
        vector<vector<int>> adj(n);
        for(int i=0;i<n-1;i++){
            int a,b; scanf("%d %d",&a,&b);
            adj[a].push_back(b); adj[b].push_back(a);
        }
        auto p1=farthest(0, adj);
        auto p2=farthest(p1.first, adj);
        int diam=p2.second;
        printf("%d\n", (diam+1)/2);
    }
    return 0;
}
