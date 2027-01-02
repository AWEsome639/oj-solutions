#include <bits/stdc++.h>
using namespace std;
int N,M;
vector<vector<pair<int,long long>>> g;
vector<long long> dij(int s){
 vector<long long> d(N+1,LLONG_MAX/2);d[s]=0;
 priority_queue<pair<long long,int>,vector<pair<long long,int>>,greater<>> pq;pq.push({0,s});
 while(!pq.empty()){auto [dd,v]=pq.top();pq.pop();if(dd>d[v])continue;
  for(auto&e:g[v]){if(dd+e.second<d[e.first]){d[e.first]=dd+e.second;pq.push({d[e.first],e.first});}}}
 return d;}
int main(){scanf("%d %d",&N,&M);g.assign(N+1,{});
 for(int i=0;i<M;i++){int a,b;long long c;scanf("%d %d %lld",&a,&b,&c);g[a].push_back({b,c});g[b].push_back({a,c});}
 auto d1=dij(1),dn=dij(N);
 for(int k=1;k<=N;k++)printf("%lld\n",d1[k]+dn[k]);
 return 0;}
