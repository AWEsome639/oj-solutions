#include <cstdio>
#include <vector>
#include <queue>
using namespace std;
typedef long long ll;
const ll INF=(ll)4e18;
vector<ll> dijkstra(int n, const vector<vector<pair<int,ll>>>& g, int s){
    vector<ll> d(n+1, INF);
    priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<>> pq;
    d[s]=0; pq.push({0,s});
    while(!pq.empty()){
        auto [du,u]=pq.top(); pq.pop();
        if(du>d[u]) continue;
        for(auto&e:g[u]) if(d[e.first]>du+e.second){ d[e.first]=du+e.second; pq.push({d[e.first],e.first}); }
    }
    return d;
}
int main(){
    int n,m;
    if(scanf("%d %d",&n,&m)!=2)return 0;
    vector<vector<pair<int,ll>>> g(n+1), rg(n+1);
    for(int i=0;i<m;i++){
        int u,v; ll w;
        if(scanf("%d %d %lld",&u,&v,&w)!=3) return 0;
        g[u].push_back({v,w});
        rg[v].push_back({u,w});
    }
    auto d1=dijkstra(n,g,1);    // 1 -> i
    auto d2=dijkstra(n,rg,1);   // i -> 1（反向图上从 1 出发）
    ll ans=0;
    for(int i=2;i<=n;i++) ans += d1[i] + d2[i];
    printf("%lld\n", ans);
    return 0;
}
