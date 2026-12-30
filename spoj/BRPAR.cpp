#include <cstdio>
using namespace std;
typedef long long ll;
const ll MOD=1000000007LL;
ll fact[2100], invf[2100];
ll pw(ll b,ll e){ ll r=1; b%=MOD; while(e){ if(e&1) r=r*b%MOD; b=b*b%MOD; e>>=1;} return r; }
int main(){
  fact[0]=1;
  for(int i=1;i<2100;i++) fact[i]=fact[i-1]*i%MOD;
  invf[2099]=pw(fact[2099],MOD-2);
  for(int i=2098;i>=0;i--) invf[i]=invf[i+1]*(i+1)%MOD;
  int T; if(scanf("%d",&T)!=1) return 0;
  while(T--){
    int m; scanf("%d",&m);
    int K=0; ll den=1;
    for(int i=0;i<m;i++){ int k; scanf("%d",&k); K+=k; den=den*invf[k]%MOD; }
    ll ans = fact[2*K]%MOD * invf[K+1]%MOD * den%MOD;
    printf("%lld\n", ans);
  }
  return 0;
}
