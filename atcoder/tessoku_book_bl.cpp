#include <bits/stdc++.h>
typedef long long ll;struct E{int to;ll w;};
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;
std::vector<std::vector<E>> g(N+1);
for(int i=0;i<M;i++){int a,b;ll c;scanf("%d %d %lld",&a,&b,&c);g[a].push_back({b,c});g[b].push_back({a,c});}
const ll INF=(ll)4e18;std::vector<ll> d(N+1,INF);d[1]=0;
std::priority_queue<std::pair<ll,int>,std::vector<std::pair<ll,int>>,std::greater<std::pair<ll,int>>> pq;pq.push({0,1});
while(!pq.empty()){auto p=pq.top();pq.pop();int v=p.second;if(p.first>d[v])continue;
 for(auto&e:g[v])if(d[e.to]>d[v]+e.w){d[e.to]=d[v]+e.w;pq.push({d[e.to],e.to});}}
for(int i=1;i<=N;i++)printf("%lld\n",d[i]>=INF?-1:d[i]);return 0;}
