#include <bits/stdc++.h>
typedef long long ll;typedef std::pair<ll,ll> PLL;struct E{int to;ll c;int d;};
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;
std::vector<std::vector<E>> g(N+1);
for(int i=0;i<M;i++){int a,b,c,d;scanf("%d %d %d %d",&a,&b,&c,&d);
 g[a].push_back({b,c,d});g[b].push_back({a,c,d});}
const ll BIG=(ll)4e18;std::vector<PLL> dist(N+1,{BIG,BIG});dist[1]={0,0};
typedef std::pair<PLL,int> Node;
std::priority_queue<Node,std::vector<Node>,std::greater<Node>> pq;pq.push({dist[1],1});
while(!pq.empty()){Node nd=pq.top();pq.pop();PLL cur=nd.first;int v=nd.second;
 if(cur!=dist[v])continue;
 for(auto&e:g[v]){PLL nx={cur.first+e.c,cur.second-e.d};
  if(nx<dist[e.to]){dist[e.to]=nx;pq.push({nx,e.to});}}}
printf("%lld %lld\n",dist[N].first,-dist[N].second);return 0;}
