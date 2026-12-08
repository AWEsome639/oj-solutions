#include <cstdio>
int main(){int n,k;if(scanf("%d %d",&n,&k)!=2)return 0;
 static long long S[1005][1005];S[0][0]=1;
 for(int i=1;i<=n;i++)for(int j=1;j<=k&&j<=i;j++)S[i][j]=S[i-1][j-1]+(long long)j*S[i-1][j];
 printf("%lld\n",S[n][k]);return 0;}
