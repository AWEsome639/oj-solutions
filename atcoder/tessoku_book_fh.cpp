#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=1000000007LL;
static ll pw(ll b,ll e){ ll r=1%MOD; b%=MOD; while(e){ if(e&1) r=r*b%MOD; b=b*b%MOD; e>>=1; } return r; }
int main(){
  long long W; if(scanf("%lld",&W)!=1) return 0;
  ll ans=12%MOD*pw(7,W-1)%MOD;
  printf("%lld\n",ans);
  return 0;
}
