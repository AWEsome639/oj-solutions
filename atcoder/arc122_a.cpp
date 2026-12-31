#include <cstdio>
#include <vector>
typedef long long ll;
const ll MOD=1000000007LL;
int main(){
  int n; if(scanf("%d",&n)!=1) return 0;
  std::vector<ll> a(n), E(n+2,0);
  for(int i=0;i<n;i++) scanf("%lld",&a[i]);
  E[0]=1; if(n>=2) E[1]=2;
  for(int m=2;m<=n;m++) E[m]=(E[m-1]+E[m-2])%MOD;
  ll ans=E[n-1]%MOD*a[0]%MOD;
  for(int i=1;i<n;i++){
    ll plus=E[i-1]*E[n-1-i]%MOD;
    ll q=(i-1==0)?1:E[i-2];
    ll p=(n-1-i==0)?1:E[n-i-2];
    ll minus=q%MOD*(p%MOD)%MOD;
    ll coef=((plus-minus)%MOD+MOD)%MOD;
    ans=(ans+coef*a[i])%MOD;
  }
  printf("%lld\n",ans%MOD);
  return 0;
}
