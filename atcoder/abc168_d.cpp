#include <cstdio>
#include <vector>
#include <queue>
using namespace std;
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;
vector<vector<int> > g(n);
for(int i=0;i<m;i++){int a,b;scanf("%d %d",&a,&b);--a;--b;g[a].push_back(b);g[b].push_back(a);}
vector<int> par(n,-1),dist(n,-1);
queue<int> qu;qu.push(0);dist[0]=0;
while(!qu.empty()){int v=qu.front();qu.pop();
 for(size_t i=0;i<g[v].size();i++){int u=g[v][i];if(dist[u]<0){dist[u]=dist[v]+1;par[u]=v;qu.push(u);}}}
printf("Yes\n");
for(int i=1;i<n;i++)printf("%d\n",par[i]+1);
return 0;}
