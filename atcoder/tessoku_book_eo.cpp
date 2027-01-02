#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Edge{ int to, rev; ll cap; };
struct Dinic{
  int n; vector<vector<Edge>> g; vector<int> level, it;
  Dinic(int n):n(n),g(n),level(n),it(n){}
  void add(int u,int v,ll c){
    g[u].push_back((Edge){v,(int)g[v].size(),c});
    g[v].push_back((Edge){u,(int)g[u].size()-1,0});
  }
  bool bfs(int s,int t){
    fill(level.begin(),level.end(),-1);
    queue<int> q; level[s]=0; q.push(s);
    while(!q.empty()){
      int v=q.front(); q.pop();
      for(size_t i=0;i<g[v].size();i++){
        Edge &e=g[v][i];
        if(e.cap>0 && level[e.to]<0){ level[e.to]=level[v]+1; q.push(e.to); }
      }
    }
    return level[t]>=0;
  }
  ll dfs(int v,int t,ll f){
    if(v==t) return f;
    for(int &i=it[v]; i<(int)g[v].size(); i++){
      Edge &e=g[v][i];
      if(e.cap>0 && level[e.to]==level[v]+1){
        ll d=dfs(e.to,t,min(f,e.cap));
        if(d>0){ e.cap-=d; g[e.to][e.rev].cap+=d; return d; }
      }
    }
    return 0;
  }
  ll maxflow(int s,int t){
    ll flow=0;
    while(bfs(s,t)){
      fill(it.begin(),it.end(),0);
      while(true){ ll f=dfs(s,t,(ll)4e18); if(f==0) break; flow+=f; }
    }
    return flow;
  }
};
int main(){
  int N,M; if(scanf("%d %d",&N,&M)!=2) return 0;
  vector<ll> P(N+1);
  for(int i=1;i<=N;i++) scanf("%lld",&P[i]);
  int S=0, T=N+1;
  Dinic din(N+2);
  ll total=0;
  for(int i=1;i<=N;i++){
    if(P[i]>0){ din.add(S,i,P[i]); total+=P[i]; }
    else if(P[i]<0){ din.add(i,T,-P[i]); }
  }
  const ll BIG=(ll)1e15;
  for(int j=0;j<M;j++){ int a,b; scanf("%d %d",&a,&b); din.add(a,b,BIG); }
  ll cut=din.maxflow(S,T);
  printf("%lld\n",total-cut);
  return 0;
}
