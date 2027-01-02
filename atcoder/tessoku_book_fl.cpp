#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
  int N,M; if(scanf("%d %d",&N,&M)!=2) return 0;
  vector<vector<pair<int,ll>>> g(N+1);
  for(int i=0;i<M;i++){ int a,b; ll c; scanf("%d %d %lld",&a,&b,&c); g[a].push_back(make_pair(b,c)); g[b].push_back(make_pair(a,c)); }
  const ll INF=(ll)4e18;
  vector<ll> d1(N+1,INF), dn(N+1,INF);
  vector<int> srcs; srcs.push_back(1); srcs.push_back(N);
  vector<vector<ll>*> outs; outs.push_back(&d1); outs.push_back(&dn);
  for(int k=0;k<2;k++){
    int s=srcs[k]; vector<ll>& d=*outs[k];
    d[s]=0;
    priority_queue<pair<ll,int>,vector<pair<ll,int>>,greater<pair<ll,int>>> pq;
    pq.push(make_pair((ll)0,s));
    while(!pq.empty()){
      pair<ll,int> t=pq.top(); pq.pop();
      ll dd=t.first; int v=t.second;
      if(dd>d[v]) continue;
      for(size_t i=0;i<g[v].size();i++){
        int u=g[v][i].first; ll w=g[v][i].second;
        if(dd+w<d[u]){ d[u]=dd+w; pq.push(make_pair(d[u],u)); }
      }
    }
  }
  if(d1[N]>=INF){ printf("0\n"); return 0; }
  ll D=d1[N]; int ans=0;
  for(int v=1;v<=N;v++) if(d1[v]<INF&&dn[v]<INF&&d1[v]+dn[v]==D) ans++;
  printf("%d\n",ans);
  return 0;
}
