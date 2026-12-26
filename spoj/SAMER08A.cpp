#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int N,M;
    while(scanf("%d %d",&N,&M)==2 && (N||M)){
        int S,D; scanf("%d %d",&S,&D);
        struct E{int u,v,w;};
        vector<E> edges(M);
        vector<vector<pair<int,int>>> g(N), rg(N);
        for(int i=0;i<M;i++){
            int u,v,w; scanf("%d %d %d",&u,&v,&w);
            edges[i]={u,v,w};
            g[u].push_back({v,w});
            rg[v].push_back({u,w});
        }
        const ll INF=4e18;
        auto dijk=[&](const vector<vector<pair<int,int>>> &adj,int src)->vector<ll>{
            vector<ll> dist(N, INF);
            priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<pair<ll,int>>> pq;
            dist[src]=0; pq.push({0,src});
            while(!pq.empty()){
                auto [du,u]=pq.top(); pq.pop();
                if(du!=dist[u]) continue;
                for(auto &pr: adj[u]){
                    int v=pr.first, w=pr.second;
                    if(du+w<dist[v]){ dist[v]=du+w; pq.push({dist[v],v}); }
                }
            }
            return dist;
        };
        vector<ll> ds=dijk(g,S), dd=dijk(rg,D);
        ll L=ds[D];
        if(L>=INF){
            printf("-1\n"); continue;
        }
        vector<vector<pair<int,int>>> g2(N);
        for(auto &e: edges){
            bool onShortest = (ds[e.u]<INF && dd[e.v]<INF && ds[e.u]+e.w+dd[e.v]==L);
            if(!onShortest) g2[e.u].push_back({e.v,e.w});
        }
        vector<ll> d2=dijk(g2,S);
        if(d2[D]>=INF) printf("-1\n");
        else printf("%lld\n", d2[D]);
    }
    return 0;
}
