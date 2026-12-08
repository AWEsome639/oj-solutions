#include <cstdio>
using namespace std;
typedef long long ll;
const ll MOD=10007;
ll powmod(ll a,ll e){
    a%=MOD; ll r=1;
    while(e){ if(e&1) r=r*a%MOD; a=a*a%MOD; e>>=1; }
    return r;
}
int main(){
    ll a,b,k,n,m;
    if(scanf("%lld %lld %lld %lld %lld",&a,&b,&k,&n,&m)!=5)return 0;
    // C(k, n) * a^n * b^m  mod 10007
    ll C=1;
    for(ll i=1;i<=n;i++){
        C = C * ((k-i+1)%MOD) % MOD;      // 分子
        C = C * powmod(i, MOD-2) % MOD;   // 分母用费马小定理（MOD 是素数）
    }
    ll ans = C * powmod(a,n) % MOD * powmod(b,m) % MOD;
    printf("%lld\n", ans);
    return 0;
}
