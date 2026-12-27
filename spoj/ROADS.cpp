#include <bits/stdc++.h>
using namespace std;
struct Edge{int to,len,toll;};
int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    while(t--){
        int K,N,R;
        scanf("%d %d %d",&K,&N,&R);
        vector<vector<Edge>> adj(N+1);
        for(int i=0;i<R;i++){
            int s,d,l,to; scanf("%d %d %d %d",&s,&d,&l,&to);
            adj[s].push_back({d,l,to});
        }
        int W=K+1;
        const int INF=1e9;
        vector<int> dist((size_t)(N+1)*W, INF);
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
        dist[1*W+0]=0;
        pq.push({0,1*W+0});
        int ans=-1;
        while(!pq.empty()){
            auto [du,id]=pq.top(); pq.pop();
            if(du!=dist[id]) continue;
            int u=id/W, c=id%W;
            if(u==N){ ans=du; break; }
            for(const Edge &e: adj[u]){
                int nc=c+e.toll;
                if(nc>K) continue;
                int nid=e.to*W+nc;
                int nd=du+e.len;
                if(nd<dist[nid]){
                    dist[nid]=nd;
                    pq.push({nd,nid});
                }
            }
        }
        printf("%d\n", ans);
    }
    return 0;
}
