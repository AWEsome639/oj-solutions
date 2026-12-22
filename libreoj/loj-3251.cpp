#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=1000000007;
ll pw(ll a,ll b){ll r=1;a%=MOD;while(b){if(b&1)r=r*a%MOD;a=a*a%MOD;b>>=1;}return r;}
int main(){int N;if(scanf("%d",&N)!=1)return 0;
 vector<ll> fact(N+1,1),invf(N+1,1);for(int i=1;i<=N;i++)fact[i]=fact[i-1]*i%MOD;invf[N]=pw(fact[N],MOD-2);for(int i=N;i>=1;i--)invf[i-1]=invf[i]*i%MOD;
 vector<vector<ll>> dp(N+1,vector<ll>(N+1,0));dp[0][0]=1;
 for(int i=1;i<=N;i++){ // contestant i can be in T
   for(int j=N;j>=i;j--)for(int t=N;t>=1;t--){dp[j][t]=(dp[j][t]+dp[j-i][t-1]*invf[i])%MOD;}
 }
 ll nothappy=0;
 for(int j=0;j<=N;j++)for(int t=0;t<=N;t++){ll c=dp[j][t];if(!c)continue;
   ll ways=fact[N]*invf[N-j]%MOD*pw(N-t,N-j)%MOD*c%MOD;
   if(t&1)nothappy=(nothappy-ways)%MOD;else nothappy=(nothappy+ways)%MOD;
 }
 nothappy=(nothappy+MOD)%MOD;
 ll total=pw(N,N);
 ll ans=(total-nothappy)%MOD;if(ans<0)ans+=MOD;
 printf("%lld\n",ans);return 0;}
