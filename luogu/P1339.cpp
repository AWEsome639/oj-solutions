#include <cstdio>
#include <vector>
#include <queue>
using namespace std;
typedef long long ll;
int main(){
    int n,m,s,t;
    if(scanf("%d %d %d %d",&n,&m,&s,&t)!=4)return 0;
    vector<vector<pair<int,ll>>> g(n+1);
    for(int i=0;i<m;i++){
        int u,v; ll w;
        if(scanf("%d %d %lld",&u,&v,&w)!=3) return 0;
        g[u].push_back({v,w});
        g[v].push_back({u,w});
    }
    const ll INF=(ll)4e18;
    vector<ll> d(n+1, INF);
    priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<>> pq;
    d[s]=0; pq.push({0,s});
    while(!pq.empty()){
        auto [du,u]=pq.top(); pq.pop();
        if(du>d[u]) continue;
        for(auto&e:g[u]){
            int v=e.first; ll w=e.second;
            if(d[v]>du+w){ d[v]=du+w; pq.push({d[v],v}); }
        }
    }
    printf("%lld\n", d[t]);
    return 0;
}
