#include <cstdio>
#include <vector>
#include <queue>
#include <cstring>
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;
static std::vector<int> g[1000005];for(int i=0;i<m;i++){int a,b;scanf("%d %d",&a,&b);g[a].push_back(b);g[b].push_back(a);}
static int dist[1000005],cnt[1000005];memset(dist,-1,sizeof(dist));
std::queue<int> q;dist[1]=0;cnt[1]=1;q.push(1);
while(!q.empty()){int u=q.front();q.pop();
 for(int v:g[u]){if(dist[v]==-1){dist[v]=dist[u]+1;cnt[v]=cnt[u];q.push(v);}
  else if(dist[v]==dist[u]+1){cnt[v]=(cnt[v]+cnt[u])%100003;}}}
for(int i=1;i<=n;i++)printf("%d\n",cnt[i]%100003);return 0;}
