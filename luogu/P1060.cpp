#include <cstdio>
#include <algorithm>
int main(){int N,m;if(scanf("%d %d",&N,&m)!=2)return 0;
static long long dp[30005];for(int i=0;i<m;i++){int v,p;scanf("%d %d",&v,&p);long long w=(long long)v*p;
 for(int j=N;j>=v;j--)dp[j]=std::max(dp[j],dp[j-v]+w);}
printf("%lld\n",dp[N]);return 0;}
