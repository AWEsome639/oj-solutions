#include <cstdio>
#include <vector>
#include <cstdlib>
using namespace std;
typedef long long ll;
const ll MOD = 500000003LL;
ll pw(ll b, ll e){ ll r=1; b%=MOD; while(e){ if(e&1) r=r*b%MOD; b=b*b%MOD; e>>=1; } return r; }
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    ll X, Y; if(scanf("%lld %lld",&X,&Y)!=2) return 0;
    if (X < 0) X = -X;
    if (Y < 0) Y = -Y;
    if (X + Y > N || ((N - X - Y) % 2 != 0)) { printf("0\n"); return 0; }
    vector<ll> fac(N+1), ifac(N+1);
    fac[0]=1;
    for(int i=1;i<=N;i++) fac[i]=fac[i-1]*(ll)i%MOD;
    ifac[N]=pw(fac[N], MOD-2);
    for(int i=N;i>=1;i--) ifac[i-1]=ifac[i]*(ll)i%MOD;
    ll K = (N - X - Y) / 2;
    ll ans = 0;
    for (ll w = 0; w <= K; w++) {
        ll s = K - w;
        ll t = fac[N] * ifac[w+X] % MOD * ifac[w] % MOD * ifac[s+Y] % MOD * ifac[s] % MOD;
        ans += t; if (ans >= MOD) ans -= MOD;
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
