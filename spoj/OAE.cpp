#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll modpow(ll a,ll e,ll m){
    ll r=1%m;
    while(e>0){
        if(e&1) r=(__int128)r*a%m;
        a=(__int128)a*a%m;
        e>>=1;
    }
    return r;
}
int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    const ll MOD=314159, INV2=157080;
    while(t--){
        ll n; scanf("%lld",&n);
        ll ans=(modpow(10,n,MOD)+modpow(8,n,MOD))%MOD;
        ans=ans*INV2%MOD;
        printf("%lld\n",ans);
    }
    return 0;
}
