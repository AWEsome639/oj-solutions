#include <bits/stdc++.h>
using namespace std;
struct E{ int to; long long C,D; };
long long cost(long long t,long long C,long long D){
    long long q = D/(t+1);
    return t + C + q;
}
int main(){
    int N,M;
    if(scanf("%d %d",&N,&M)!=2) return 0;
    vector<vector<E>> adj(N);
    for(int i=0;i<M;i++){ int a,b; long long C,D; scanf("%d %d %lld %lld",&a,&b,&C,&D); --a;--b; adj[a].push_back({b,C,D}); adj[b].push_back({a,C,D}); }
    const long long INF=LLONG_MAX/4;
    vector<long long> dist(N,INF);
    priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<pair<long long,int>>> pq;
    dist[0]=0; pq.push({0,0});
    while(!pq.empty()){
        auto [d,v]=pq.top(); pq.pop();
        if(d!=dist[v]) continue;
        for(auto &e : adj[v]){
            // choose best departure time t >= d
            long long best=cost(d,e.C,e.D);
            long long s=(long long)sqrt((double)e.D);
            for(long long t0=s-3;t0<=s+4;t0++){
                long long t=max(d,t0);
                if(t<0) continue;
                best=min(best, cost(t,e.C,e.D));
            }
            long long nd=best;
            if(nd<dist[e.to]){ dist[e.to]=nd; pq.push({nd,e.to}); }
        }
    }
    if(dist[N-1]>=INF/2) printf("-1\n"); else printf("%lld\n", dist[N-1]);
    return 0;
}
