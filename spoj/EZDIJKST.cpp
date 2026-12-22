#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int T;if(scanf("%d",&T)!=1)return 0;while(T--){int V,K;scanf("%d %d",&V,&K);vector<vector<pair<int,ll>>> adj(V+1);for(int i=0;i<K;i++){int u,v;ll w;scanf("%d %d %lld",&u,&v,&w);adj[u].push_back({v,w});}int s,t;scanf("%d %d",&s,&t);const ll INF=4e18;vector<ll>d(V+1,INF);priority_queue<pair<ll,int>,vector<pair<ll,int>>,greater<pair<ll,int>>> pq;d[s]=0;pq.push({0,s});while(!pq.empty()){auto [du,u]=pq.top();pq.pop();if(du!=d[u])continue;for(auto&e:adj[u]){ll nd=du+e.second;if(nd<d[e.first]){d[e.first]=nd;pq.push({nd,e.first});}}}if(d[t]>=INF)puts("NO");else printf("%lld\n",d[t]);}return 0;}
