#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
ll mpow(ll a,ll e){ ll r=1; a%=MOD; while(e>0){ if(e&1) r=r*a%MOD; a=a*a%MOD; e>>=1;} return r; }
int main(){
    ll N,M,K; scanf("%lld %lld %lld",&N,&M,&K);
    vector<ll> fact(N+1,1), inv(N+1,1);
    for(ll i=1;i<=N;i++) fact[i]=fact[i-1]*i%MOD;
    inv[N]=mpow(fact[N],MOD-2);
    for(ll i=N;i>=1;i--) inv[i-1]=inv[i]*i%MOD;
    ll ans=0;
    for(ll k=0;k<=K && k<=N-1;k++){
        ll c = fact[N-1]*inv[k]%MOD*inv[N-1-k]%MOD;
        ll ways = c * M %MOD * mpow(M-1, N-1-k) %MOD;
        ans = (ans+ways)%MOD;
    }
    printf("%lld\n",ans);
    return 0;
}
