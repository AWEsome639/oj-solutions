#include <cstdio>
#include <vector>
typedef long long ll;
static const ll MOD = 1000000007LL;
static ll pw(ll b,ll e){ ll r=1; b%=MOD; while(e>0){ if(e&1) r=r*b%MOD; b=b*b%MOD; e>>=1; } return r; }
int main(){
    long long N,M,K;
    if(scanf("%lld %lld %lld",&N,&M,&K)!=3) return 0;
    long long mn = N<M?N:M;
    if(K>mn){ printf("0\n"); return 0; }
    int k=(int)K;
    std::vector<ll> fact(k+1,1), invfact(k+1,1);
    for(int i=1;i<=k;i++) fact[i]=fact[i-1]*i%MOD;
    invfact[k]=pw(fact[k],MOD-2);
    for(int i=k;i>=1;i--) invfact[i-1]=invfact[i]*i%MOD;
    ll a=1,b=1;
    /* C(N,k) = prod_{i=0..k-1}(N-i) / k! */
    for(int i=0;i<k;i++) a = a * (((N-i)%MOD+MOD)%MOD) % MOD;
    for(int i=0;i<k;i++) b = b * (((M-i)%MOD+MOD)%MOD) % MOD;
    ll ans = a%MOD * b%MOD * invfact[k]%MOD * invfact[k]%MOD * fact[k]%MOD;
    printf("%lld\n", ans);
    return 0;
}
