#include <cstdio>
#include <vector>
#include <queue>
typedef long long ll;
int main(){int n,p;if(scanf("%d %d",&n,&p)!=2)return 0;
static ll C[128],U[128];for(int i=1;i<=n;i++)scanf("%lld %lld",&C[i],&U[i]);
static std::vector<std::pair<int,ll>> g[128];static int indeg[128]={0};static int outdeg[128]={0};
for(int i=0;i<p;i++){int a,b;ll w;scanf("%d %d %lld",&a,&b,&w);g[a].push_back({b,w});indeg[b]++;outdeg[a]++;}
std::queue<int> q;for(int i=1;i<=n;i++)if(indeg[i]==0)q.push(i);
while(!q.empty()){int u=q.front();q.pop();
 C[u]-=U[u];
 if(C[u]>0)for(auto&e:g[u])C[e.first]+=e.second*C[u];
 for(auto&e:g[u]){if(--indeg[e.first]==0)q.push(e.first);}}
bool any=false;for(int i=1;i<=n;i++)if(outdeg[i]==0&&C[i]>0){printf("%d %lld\n",i,C[i]);any=true;}
if(!any)printf("NULL\n");return 0;}
