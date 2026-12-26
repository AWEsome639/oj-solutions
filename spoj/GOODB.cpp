#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll modpow(ll a,ll e,ll m){
    ll r=1;
    while(e){ if(e&1) r=r*a%m; a=a*a%m; e>>=1; }
    return r;
}
int main(){
    int N,W,T,R;
    if(scanf("%d %d %d %d",&N,&W,&T,&R)!=4) return 0;
    const ll MOD=1000000007LL;
    ll fact[305]; fact[0]=1;
    for(int i=1;i<=N;i++) fact[i]=fact[i-1]*i%MOD;
    ll ans=fact[N];
    ans=ans*modpow(fact[W],MOD-2,MOD)%MOD;
    ans=ans*modpow(fact[T],MOD-2,MOD)%MOD;
    ans=ans*modpow(fact[R],MOD-2,MOD)%MOD;
    printf("%lld\n",ans);
    return 0;
}
