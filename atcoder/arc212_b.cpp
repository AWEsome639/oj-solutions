#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int N, M;
    if(scanf("%d %d",&N,&M)!=2) return 0;
    vector<int> x(M), y(M); vector<ll> c(M);
    for(int i=0;i<M;i++) scanf("%d %d %lld",&x[i],&y[i],&c[i]);
    // directed arcs x_i -> y_i ; need path y_1 -> x_1
    vector<vector<pair<int,ll>>> g(N+1);
    for(int i=0;i<M;i++) g[x[i]].push_back({y[i], c[i]});
    int s = y[0], t = x[0];
    if(s==t){ printf("%lld\n", c[0]); return 0; }
    const ll INF = (ll)4e18;
    vector<ll> d(N+1, INF);
    priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<pair<ll,int>>> pq;
    d[s]=0; pq.push({0,s});
    while(!pq.empty()){
        auto [dd,u]=pq.top(); pq.pop();
        if(dd!=d[u]) continue;
        if(u==t) break;
        for(auto [v,w]: g[u]) if(dd+w<d[v]){ d[v]=dd+w; pq.push({d[v],v}); }
    }
    if(d[t]>=INF) printf("-1\n");
    else printf("%lld\n", c[0]+d[t]);
    return 0;
}
