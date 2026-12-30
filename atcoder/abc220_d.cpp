#include <cstdio>
typedef long long ll;
const ll MOD=998244353;
int main(){int n;scanf("%d",&n);int a;scanf("%d",&a);ll dp[10]={0};dp[a]=1;for(int i=1;i<n;i++){int b;scanf("%d",&b);ll nd[10]={0};for(int v=0;v<10;v++){if(!dp[v])continue;nd[(v+b)%10]=(nd[(v+b)%10]+dp[v])%MOD;nd[(v*b)%10]=(nd[(v*b)%10]+dp[v])%MOD;}for(int v=0;v<10;v++)dp[v]=nd[v];}for(int v=0;v<10;v++)printf("%lld\n",dp[v]%MOD);return 0;}
