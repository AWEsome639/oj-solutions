#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007LL;
static ll pw(ll b, ll e){ ll r=1%MOD; b%=MOD; while(e>0){ if(e&1) r=r*b%MOD; b=b*b%MOD; e>>=1; } return r; }
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    ll inv2 = pw(2, MOD-2), inv24 = pw(24, MOD-2);
    for(int tc=1; tc<=T; tc++){
        ll n; scanf("%lld",&n);
        ll c2 = (n%MOD) * ((n-1)%MOD+MOD) % MOD * inv2 % MOD;
        ll c4 = 0;
        if(n>=4){
            ll a = n%MOD, b=(n-1+MOD)%MOD, c=(n-2+MOD)%MOD, d=(n-3+MOD)%MOD;
            c4 = a*b%MOD*c%MOD*d%MOD*inv24%MOD;
        } else {
            c4 = 0;
        }
        ll ans = (1 + c2 + c4) % MOD;
        printf("Case %d: %lld\n", tc, ans);
    }
    return 0;
}
