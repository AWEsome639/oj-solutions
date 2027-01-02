#include <bits/stdc++.h>
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;
std::vector<std::vector<int>> g(N+1);
for(int i=0;i<M;i++){int a,b;scanf("%d %d",&a,&b);g[a].push_back(b);g[b].push_back(a);}
std::vector<int> dist(N+1,-1);std::queue<int> q;dist[1]=0;q.push(1);
while(!q.empty()){int v=q.front();q.pop();for(int u:g[v])if(dist[u]<0){dist[u]=dist[v]+1;q.push(u);}}
for(int i=1;i<=N;i++)printf("%d\n",dist[i]);return 0;}
