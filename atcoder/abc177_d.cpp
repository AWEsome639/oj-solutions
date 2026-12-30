#include <cstdio>
#include <vector>
using namespace std;
int par[200005],sz[200005];
int find(int x){while(par[x]!=x){par[x]=par[par[x]];x=par[x];}return x;}
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;
for(int i=1;i<=n;i++){par[i]=i;sz[i]=1;}
for(int i=0;i<m;i++){int a,b;scanf("%d %d",&a,&b);int ra=find(a),rb=find(b);if(ra!=rb){if(sz[ra]<sz[rb]){int t=ra;ra=rb;rb=t;}par[rb]=ra;sz[ra]+=sz[rb];}}
int best=0;for(int i=1;i<=n;i++)if(find(i)==i&&sz[i]>best)best=sz[i];
printf("%d\n",best);return 0;}
