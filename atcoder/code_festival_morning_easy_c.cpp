#include <cstdio>
#include <vector>
#include <queue>
using namespace std;
typedef long long ll;
typedef pair<ll,int> pli;
int main(){
    int n,m,s,t;
    if(scanf("%d %d %d %d",&n,&m,&s,&t)!=4) return 0;
    vector<vector<pair<int,int> > > g(n+1);
    for(int i=0;i<m;i++){
        int x,y,d; scanf("%d %d %d",&x,&y,&d);
        g[x].push_back(make_pair(y,d));
        g[y].push_back(make_pair(x,d));
    }
    const ll INF = (1LL<<60);
    vector<ll> ds(n+1,INF), dt(n+1,INF);
    priority_queue<pli, vector<pli>, greater<pli> > pq;
    ds[s]=0; pq.push(make_pair(0,s));
    while(!pq.empty()){
        pli p=pq.top(); pq.pop();
        if(p.first!=ds[p.second]) continue;
        int v=p.second;
        for(size_t i=0;i<g[v].size();i++){
            int to=g[v][i].first, w=g[v][i].second;
            if(ds[v]+w<ds[to]){ ds[to]=ds[v]+w; pq.push(make_pair(ds[to],to)); }
        }
    }
    dt[t]=0; pq.push(make_pair(0,t));
    while(!pq.empty()){
        pli p=pq.top(); pq.pop();
        if(p.first!=dt[p.second]) continue;
        int v=p.second;
        for(size_t i=0;i<g[v].size();i++){
            int to=g[v][i].first, w=g[v][i].second;
            if(dt[v]+w<dt[to]){ dt[to]=dt[v]+w; pq.push(make_pair(dt[to],to)); }
        }
    }
    int ans=-1;
    for(int v=1;v<=n;v++){
        if(v==s||v==t) continue;
        if(ds[v]==INF||dt[v]==INF) continue;
        if(ds[v]==dt[v]){ ans=v; break; }
    }
    printf("%d\n",ans);
    return 0;
}
