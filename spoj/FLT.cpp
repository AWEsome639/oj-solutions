#include <cstdio>
typedef long long ll;
static const ll M=1000000007LL;
static ll pw(ll b,ll e){ll r=1%M;b%=M;while(e>0){if(e&1)r=r*b%M;b=b*b%M;e>>=1;}return r;}
int main(){
    ll n,term,p;
    if(scanf("%lld %lld %lld",&n,&term,&p)!=3) return 0;
    ll t=((term%M)+M)%M;
    if(n<=1){ printf("%lld\n",t); return 0; }
    ll inv=pw(pw(p%M,n-1),M-2);
    printf("%lld\n",t*inv%M);
    return 0;
}
