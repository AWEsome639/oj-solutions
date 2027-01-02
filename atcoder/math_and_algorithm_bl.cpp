#include <bits/stdc++.h>
typedef long long ll;
struct E{int to;ll w;};
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;
std::vector<std::vector<E>> g(N+1);
for(int i=0;i<M;i++){int a,b;ll c;scanf("%d %d %lld",&a,&b,&c);g[a].push_back({b,c});g[b].push_back({a,c});}
const ll INF=(ll)4e18;
std::vector<ll> dist(N+1,INF);dist[1]=0;
std::priority_queue<std::pair<ll,int>,std::vector<std::pair<ll,int>>,std::greater<std::pair<ll,int>>> pq;
pq.push({0,1});
while(!pq.empty()){auto pr=pq.top();pq.pop();int v=pr.second;ll dv=pr.first;if(dv>dist[v])continue;
 for(auto&e:g[v])if(dist[e.to]>dv+e.w){dist[e.to]=dv+e.w;pq.push({dist[e.to],e.to});}}
if(dist[N]>=INF)printf("-1\n");else printf("%lld\n",dist[N]);return 0;}
