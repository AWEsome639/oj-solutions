#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007LL;
ll pw(ll a,ll e){ ll r=1; a%=MOD; while(e){ if(e&1) r=r*a%MOD; a=a*a%MOD; e>>=1;} return r; }
int main(){
    int N; ll M;
    if(scanf("%d %lld",&N,&M)!=2) return 0;
    vector<int> ex;
    for(ll p=2;p*p<=M;p++){
        if(M%p==0){ int c=0; while(M%p==0){ M/=p; c++; } ex.push_back(c); }
    }
    if(M>1) ex.push_back(1);
    int mx=0;
    for(size_t i=0;i<ex.size();i++) mx=max(mx,ex[i]);
    int lim=mx+N+5;
    vector<ll> f(lim+1), inv(lim+1);
    f[0]=1; for(int i=1;i<=lim;i++) f[i]=f[i-1]*i%MOD;
    inv[lim]=pw(f[lim],MOD-2);
    for(int i=lim;i>=1;i--) inv[i-1]=inv[i]*i%MOD;
    ll ans=1;
    for(size_t i=0;i<ex.size();i++){
        int e=ex[i];
        ll c=f[e+N-1]*inv[e]%MOD*inv[N-1]%MOD;
        ans=ans*c%MOD;
    }
    printf("%lld\n",ans);
    return 0;
}
