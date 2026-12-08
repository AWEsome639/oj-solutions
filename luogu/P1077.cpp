#include <cstdio>
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;static int a[128];for(int i=1;i<=n;i++)scanf("%d",&a[i]);
static long long f[128][128];f[0][0]=1;
for(int i=1;i<=n;i++)for(int j=0;j<=m;j++){long long s=0;
 for(int k=0;k<=a[i]&&k<=j;k++)s=(s+f[i-1][j-k])%1000007;
 f[i][j]=s;}
printf("%lld\n",f[n][m]%1000007);return 0;}
