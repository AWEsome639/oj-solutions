#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,M; long long T;
    if(scanf("%d %d %lld",&N,&M,&T)!=3) return 0;
    vector<long long> A(N+1);
    for(int i=1;i<=N;i++) scanf("%lld",&A[i]);
    vector<vector<pair<int,long long>>> g(N+1), rg(N+1);
    for(int i=0;i<M;i++){
        int a,b; long long c; scanf("%d %d %lld",&a,&b,&c);
        g[a].push_back({b,c}); rg[b].push_back({a,c});
    }
    const long long INF=LLONG_MAX/4;
    auto dijk=[&](vector<vector<pair<int,long long>>> &gr){
        vector<long long> dist(N+1,INF);
        priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<pair<long long,int>>> pq;
        dist[1]=0; pq.push({0,1});
        while(!pq.empty()){
            auto [d,v]=pq.top(); pq.pop();
            if(d>dist[v]) continue;
            for(auto &e:gr[v]){ long long nd=d+e.second; if(nd<dist[e.first]){ dist[e.first]=nd; pq.push({nd,e.first}); } }
        }
        return dist;
    };
    vector<long long> d1=dijk(g), d2=dijk(rg);
    long long ans=0;
    for(int v=1;v<=N;v++){
        if(d1[v]>=INF||d2[v]>=INF) continue;
        long long use=d1[v]+d2[v];
        if(use<=T){ long long gain=A[v]*(T-use); if(gain>ans) ans=gain; }
    }
    printf("%lld\n",ans);
    return 0;
}
