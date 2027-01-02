#include <bits/stdc++.h>
typedef long long ll;const ll MOD=1000000007LL;
ll modpow(ll b,ll e){ll r=1;b%=MOD;while(e){if(e&1)r=r*b%MOD;b=b*b%MOD;e>>=1;}return r;}
int main(){int N;if(scanf("%d",&N)!=1)return 0;
std::vector<ll> fact(N+1),inv(N+1);fact[0]=1;
for(int i=1;i<=N;i++)fact[i]=fact[i-1]*i%MOD;
inv[N]=modpow(fact[N],MOD-2);
for(int i=N;i>=1;i--)inv[i-1]=inv[i]*i%MOD;
ll ans=0;
for(int i=1;i<=N;i++){ll a;scanf("%lld",&a);
 ll comb=fact[N-1]*inv[i-1]%MOD*inv[N-i]%MOD;
 ans=(ans+a%MOD*comb)%MOD;}
printf("%lld\n",ans);return 0;}
