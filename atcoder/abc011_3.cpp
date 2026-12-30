#include <cstdio>
int main(){int n;if(scanf("%d",&n)!=1)return 0;int ng[3];for(int i=0;i<3;i++)scanf("%d",&ng[i]);
int INF=1000000;int dp[305];
for(int i=0;i<=304;i++)dp[i]=INF;
dp[0]=0;
for(int v=0;v<=n;v++){if(dp[v]>=INF)continue;
 for(int d=1;d<=3;d++){int u=v+d;if(u>n)continue;
  bool bad=false;for(int t=0;t<3;t++)if(u==ng[t])bad=true;
  if(bad)continue;
  if(dp[u]>dp[v]+1)dp[u]=dp[v]+1;}}
bool ngN=false;for(int t=0;t<3;t++)if(n==ng[t])ngN=true;
if(ngN||dp[n]>100)printf("NO\n");else printf("YES\n");
return 0;}
