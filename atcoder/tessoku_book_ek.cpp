#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;
vector<vector<pair<int,long long>>>g(N+1);
for(int i=0;i<M;i++){int a,b;long long c;scanf("%d %d %lld",&a,&b,&c);g[a].push_back({b,c});g[b].push_back({a,c});}
const long long INF=(long long)4e18;
vector<long long>dist(N+1,INF);vector<int>par(N+1,0);
priority_queue<pair<long long,int>,vector<pair<long long,int>>,greater<pair<long long,int>>>pq;
dist[1]=0;pq.push({0,1});
while(!pq.empty()){auto [d,v]=pq.top();pq.pop();if(d>dist[v])continue;
for(auto [u,w]:g[v])if(dist[u]>d+w){dist[u]=d+w;par[u]=v;pq.push({dist[u],u});}}
vector<int>path;int v=N;while(v!=0){path.push_back(v);if(v==1)break;v=par[v];}
bool fst=true;for(int i=(int)path.size()-1;i>=0;i--){printf(fst?"%d":" %d",path[i]);fst=false;}printf("\n");return 0;}
