#include <cstdio>
#include <vector>
#include <queue>
#include <climits>
struct E{int to;long long t,k;};
int main(){int N,M,X,Y;if(scanf("%d %d %d %d",&N,&M,&X,&Y)!=4)return 0;
std::vector<std::vector<E>> g(N+1);
for(int i=0;i<M;i++){int a,b;long long t,k;scanf("%d %d %lld %lld",&a,&b,&t,&k);g[a].push_back({b,t,k});g[b].push_back({a,t,k});}
const long long INF=LLONG_MAX/4;
std::vector<long long> dist(N+1,INF);
std::priority_queue<std::pair<long long,int>,std::vector<std::pair<long long,int>>,std::greater<std::pair<long long,int>>> pq;
dist[X]=0;pq.push({0,X});
while(!pq.empty()){auto [d,v]=pq.top();pq.pop();if(d>dist[v])continue;
 for(auto &e:g[v]){long long w=d;if(w%e.k!=0)w+=(e.k-w%e.k);w+=e.t;
  if(w<dist[e.to]){dist[e.to]=w;pq.push({w,e.to});}}}
printf("%lld\n",dist[Y]>=INF?-1:dist[Y]);return 0;}