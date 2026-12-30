#include <cstdio>
typedef long long ll;
const ll MOD=1000000007;
int main(){ll n,m;scanf("%lld%lld",&n,&m);ll fn=1,fm=1;for(ll i=2;i<=n;i++)fn=fn*i%MOD;for(ll i=2;i<=m;i++)fm=fm*i%MOD;ll ans;if(n==m)ans=2*fn%MOD*fm%MOD;else if(n==m+1||m==n+1)ans=fn*fm%MOD;else ans=0;printf("%lld\n",ans);return 0;}
