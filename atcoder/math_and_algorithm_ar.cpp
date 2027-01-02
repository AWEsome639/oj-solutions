
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;const ll MOD=1000000007;
ll pw(ll a,ll e){ll r=1;while(e>0){if(e&1)r=r*a%MOD;a=a*a%MOD;e>>=1;}return r;}
int main(){int X,Y;if(scanf("%d %d",&X,&Y)!=2)return 0;int n=X+Y;vector<ll> f(n+1,1);
for(int i=1;i<=n;i++)f[i]=f[i-1]*i%MOD;
ll ans=f[n]*pw(f[X]*f[Y]%MOD,MOD-2)%MOD;printf("%lld\n",ans);return 0;}
