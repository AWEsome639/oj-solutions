#include <cstdio>
using namespace std;
typedef long long ll;
const ll MOD=1000000007;
ll pw(ll a,ll e){ a%=MOD; ll r=1; while(e){ if(e&1) r=r*a%MOD; a=a*a%MOD; e>>=1; } return r; }
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    // Catalan(n) = C(2n,n)/(n+1)
    ll num=1, den=1;
    for(int i=1;i<=2*n;i++){
        num=num*i%MOD;
        if(i<=n) den=den*i%MOD;
    }
    // C(2n,n) = (2n)! / (n!)^2
    ll inv=pw(den*den%MOD, MOD-2);
    ll C=num*inv%MOD;
    ll ans=C*pw(n+1, MOD-2)%MOD;
    printf("%lld\n", ans);
    return 0;
}
