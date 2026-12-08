#include <cstdio>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;
struct E{int to,w,id;};
int main(){
    int n,m; if(scanf("%d%d",&n,&m)!=2) return 0;
    vector<vector<E>> g(n+1);
    for(int i=1;i<=m;i++){int a,b,v;scanf("%d%d%d",&a,&b,&v);g[a].push_back({b,v,i});g[b].push_back({a,v,i});}
    const long long INF=1e18;
    vector<long long> dist(n+1); vector<int> pe(n+1);
    auto dij=[&](int ban, vector<int>* path)->long long{
        fill(dist.begin(),dist.end(),INF); fill(pe.begin(),pe.end(),0);
        priority_queue<pair<long long,int>,vector<pair<long long,int>>,greater<pair<long long,int>>> pq;
        dist[1]=0;pq.push({0,1});
        while(!pq.empty()){
            auto [d,u]=pq.top();pq.pop();if(d!=dist[u])continue;
            for(auto &e:g[u]){ if(e.id==ban)continue; if(dist[e.to]>d+e.w){dist[e.to]=d+e.w;pe[e.to]=e.id;pq.push({dist[e.to],e.to});} }
        }
        if(path){path->clear();int u=n;while(u!=1&&pe[u]){path->push_back(pe[u]);int pid=pe[u];int v=-1;for(auto&e:g[u])if(e.id==pid){v=e.to;break;}if(v<0)break;u=v;}}
        return dist[n];
    };
    vector<int> path; long long base=dij(0,&path);
    long long ans=base;
    for(int id:path){ long long v=dij(id,nullptr); if(v>=INF/2){ans=INF;break;} ans=max(ans,v); }
    if(ans>=INF/2) puts("-1"); else printf("%lld\n",ans);
    return 0;
}
