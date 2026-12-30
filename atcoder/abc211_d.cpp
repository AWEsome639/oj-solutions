#include <cstdio>
#include <vector>
#include <queue>
using namespace std;
const int MOD=1000000007;
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;
vector<vector<int> > g(n+1);
for(int i=0;i<m;i++){int a,b;scanf("%d %d",&a,&b);g[a].push_back(b);g[b].push_back(a);}
vector<int> dist(n+1,-1);vector<long long> ways(n+1,0);
queue<int> q;dist[1]=0;ways[1]=1;q.push(1);
while(!q.empty()){int u=q.front();q.pop();for(size_t i=0;i<g[u].size();i++){int v=g[u][i];
 if(dist[v]<0){dist[v]=dist[u]+1;ways[v]=ways[u];q.push(v);}
 else if(dist[v]==dist[u]+1){ways[v]=(ways[v]+ways[u])%MOD;}}}
printf("%lld\n",ways[n]%MOD);return 0;}
