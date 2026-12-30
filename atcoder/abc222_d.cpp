#include <cstdio>
#include <cstring>
const int MOD=998244353;
int main(){int n;scanf("%d",&n);static int a[3005],b[3005];for(int i=0;i<n;i++)scanf("%d",a+i);for(int i=0;i<n;i++)scanf("%d",b+i);static int dp[3005],nd[3005];for(int v=0;v<=3000;v++)dp[v]=(v>=a[0]&&v<=b[0])?1:0;for(int i=1;i<n;i++){long long run=0;for(int v=0;v<=3000;v++){run+=dp[v];run%=MOD;nd[v]=0;if(v>=a[i]&&v<=b[i])nd[v]=(int)run;}memcpy(dp,nd,sizeof(nd));}long long ans=0;for(int v=0;v<=3000;v++)ans=(ans+dp[v])%MOD;printf("%lld\n",ans);return 0;}
