#include <cstdio>
const long long MOD=1000000007;
int main(){int S;scanf("%d",&S);static long long dp[2005];dp[0]=1;for(int i=1;i<=S;i++){long long s=0;for(int j=3;j<=i;j++)s=(s+dp[i-j])%MOD;dp[i]=s;}printf("%lld\n",dp[S]);return 0;}
