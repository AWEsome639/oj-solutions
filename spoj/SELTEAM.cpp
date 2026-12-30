#include <cstdio>
typedef long long ll;
static const ll MOD = 8388608LL; /* 2^23 */
static ll extGcd(ll a, ll b, ll &x, ll &y){
    if(b==0){ x=1; y=0; return a; }
    ll x1,y1; ll g=extGcd(b,a%b,x1,y1);
    x=y1; y=x1-(a/b)*y1; return g;
}
static ll invMod(ll a){
    ll x,y; extGcd(((a%MOD)+MOD)%MOD, MOD, x, y);
    x%=MOD; if(x<0) x+=MOD; return x;
}
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        ll n,k; scanf("%lld %lld",&n,&k);
        ll lim = k<23?k:23;
        ll ans = 0;
        for(ll t=1;t<=lim;t++){
            /* C(n,t) mod 2^23 with 2-adic valuation */
            ll e=0, r=1;
            for(ll i=0;i<t;i++){ ll x=n-i; while((x&1)==0){ x>>=1; e++; } r = (r * (x % MOD)) % MOD; }
            for(ll i=1;i<=t;i++){ ll x=i;   while((x&1)==0){ x>>=1; e--; } r = (r * invMod(x % MOD)) % MOD; }
            ll cb;
            if(e>=23) cb = 0;
            else if(e>=0) cb = (r << e) & (MOD-1);
            else cb = (r / (1LL<<(-e)));   /* should not occur */
            ll term = cb % MOD;
            term = (term * (t % MOD)) % MOD;
            term = (term * ((1LL<<(t-1)) % MOD)) % MOD;
            ans = (ans + term) % MOD;
        }
        printf("%lld\n", ans % MOD);
    }
    return 0;
}
