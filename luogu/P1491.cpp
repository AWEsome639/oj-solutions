// P1491 集合位置：求严格第二短的简单路径长度（多解时取第一短长度；无第二短输出 -1）
// 标准做法：先求最短路并记录路径；对最短路上的每条边分别删除后重跑 Dijkstra，取候选最小
#include <bits/stdc++.h>
using namespace std;
int main(){ int n,m; if(scanf("%d %d",&n,&m)!=2) return 0;
  vector<double> xs(n+1), ys(n+1);
  for(int i=1;i<=n;i++) scanf("%lf %lf",&xs[i],&ys[i]);
  vector<pair<int,int>> edges(m);
  vector<vector<pair<int,double>>> g(n+1);
  for(int i=0;i<m;i++){ int a,b; scanf("%d %d",&a,&b);
    double w=hypot(xs[a]-xs[b], ys[a]-ys[b]);
    edges[i]={a,b}; g[a].push_back({b,w}); g[b].push_back({a,w}); }
  const double INF=1e18;
  auto dijk=[&](int banU,int banV,bool needPath, vector<int>& par){
    vector<double> d(n+1, INF); vector<int> pv(n+1,0);
    d[1]=0;
    priority_queue<pair<double,int>, vector<pair<double,int>>, greater<>> pq; pq.push({0,1});
    while(!pq.empty()){ auto [du,u]=pq.top(); pq.pop();
      if(du>d[u]+1e-12) continue;
      for(auto [v,w]:g[u]){
        if((u==banU&&v==banV)||(u==banV&&v==banU)) continue;
        if(du+w<d[v]-1e-12){ d[v]=du+w; pv[v]=u; pq.push({d[v],v}); } } }
    if(needPath){ par=pv; }
    return d;
  };
  vector<int> par;
  auto d0=dijk(-1,-1,true,par);
  if(d0[n]>=INF/2){ printf("-1\n"); return 0; }
  // 还原最短路（1->n）
  vector<pair<int,int>> path;
  for(int v=n;v!=1;){ int u=par[v]; if(!u){ break; } path.push_back({u,v}); v=u; }
  if(path.empty()){ printf("-1\n"); return 0; }
  double ans=INF;
  for(auto &e:path){
    auto d=dijk(e.first, e.second, false, par);
    if(d[n]<ans) ans=d[n];
  }
  if(ans>=INF/2) printf("-1\n");
  else printf("%.2f\n", ans);
  return 0; }
