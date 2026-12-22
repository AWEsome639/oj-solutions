#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=1000000007LL;
ll pw(ll b,ll e){ll r=1;while(e){if(e&1)r=(ll)((__int128)r*b%MOD);b=(ll)((__int128)b*b%MOD);e>>=1;}return r;}
int main(){int n;while(scanf("%d",&n)==1&&n){ll a=n%MOD;ll ans=a*((n-1)%MOD)%MOD*pw(2,n-2)%MOD;printf("%lld\n",ans);}return 0;}
