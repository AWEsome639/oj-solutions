#include <cstdio>
#include <vector>
#include <queue>
#include <algorithm>
static int hd[1005], nxt[20005], to[20005], wt[20005];
int main(){ int N,M,A,B;
 while(scanf("%d %d %d %d",&N,&M,&A,&B)==4){
  if(N==0&&M==0&&A==0&&B==0) break;
  int ec=0; for(int i=0;i<N;i++) hd[i]=-1;
  std::vector<int> X(A), Y(B);
  for(int i=0;i<A;i++) scanf("%d",&X[i]);
  for(int i=0;i<B;i++) scanf("%d",&Y[i]);
  for(int i=0;i<M;i++){ int u,v,d; scanf("%d %d %d",&u,&v,&d);
   to[ec]=v; wt[ec]=d; nxt[ec]=hd[u]; hd[u]=ec++; to[ec]=u; wt[ec]=d; nxt[ec]=hd[v]; hd[v]=ec++; }
  const long long INF=1LL<<60;
  std::vector<long long> dist(N, INF);
  std::priority_queue<std::pair<long long,int>, std::vector<std::pair<long long,int> >, std::greater<std::pair<long long,int> > > pq;
  for(int i=0;i<A;i++){ if(dist[X[i]]>0){ dist[X[i]]=0; pq.push(std::make_pair(0LL,X[i])); } }
  while(!pq.empty()){ std::pair<long long,int> t=pq.top(); pq.pop(); long long d=t.first; int u=t.second;
   if(d>dist[u]) continue;
   for(int e=hd[u]; e!=-1; e=nxt[e]){ int v=to[e]; long long nd=d+wt[e]; if(nd<dist[v]){ dist[v]=nd; pq.push(std::make_pair(nd,v)); } } }
  long long ans=INF; for(int i=0;i<B;i++) if(dist[Y[i]]<ans) ans=dist[Y[i]];
  printf("%lld\n", ans);
 }
 return 0;}
