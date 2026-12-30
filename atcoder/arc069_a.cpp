#include <cstdio>
typedef long long ll;
int main(){
  ll n,m; scanf("%lld %lld",&n,&m);
  ll ans;
  if(m>=2*n) ans=n+(m-2*n)/4; else ans=m/2;
  printf("%lld\n",ans);
}
