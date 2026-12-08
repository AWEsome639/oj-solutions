#include <cstdio>
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;
static long long dp[64][64];dp[0][1]=1;
for(int i=1;i<=m;i++)for(int j=1;j<=n;j++){int l=(j==1)?n:j-1;int r=(j==n)?1:j+1;dp[i][j]=dp[i-1][l]+dp[i-1][r];}
printf("%lld\n",dp[m][1]);return 0;}
