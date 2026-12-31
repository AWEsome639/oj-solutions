#include <cstdio>
typedef long long ll;
static const ll MOD=1000000007LL;
static ll mpow(ll b, ll e, ll m){
    ll r=1%m; b%=m;
    while(e>0){
        if(e&1) r=(r*b)%m;
        b=(b*b)%m;
        e>>=1;
    }
    return r%m;
}
int main(){
    long long a,b,c;
    while(scanf("%lld %lld %lld",&a,&b,&c)==3){
        if(a==-1 && b==-1 && c==-1) break;
        ll ans;
        if(c==0){
            ans = a % MOD;             /* exponent = 1 */
        } else if(b==0){
            ans = 1;                   /* exponent = 0, a^0 = 1 */
        } else {
            if(a % MOD == 0) ans = 0;
            else {
                ll e = mpow(b % (MOD-1), c, MOD-1);
                if(e==0) e = MOD-1;
                ans = mpow(a % MOD, e, MOD);
            }
        }
        printf("%lld\n", ans);
    }
    return 0;
}
