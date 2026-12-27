#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    const ll MOD=1000000007LL;
    // 24^{-1} mod MOD via Fermat
    auto pw=[&](ll a,ll e){ ll r=1; while(e){ if(e&1) r=r*a%MOD; a=a*a%MOD; e>>=1; } return r; };
    ll inv24=pw(24, MOD-2);
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        ll n; scanf("%lld",&n);
        if(n<4){ printf("0\n"); continue; }
        ll ans=1;
        for(int k=0;k<4;k++) ans=ans*((n-k)%MOD)%MOD;
        ans=ans*inv24%MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
