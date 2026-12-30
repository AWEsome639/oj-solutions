#include <cstdio>
typedef long long ll;
bool isp(ll n){ if(n<2) return false; for(ll i=2;i*i<=n;i++) if(n%i==0) return false; return true; }
int main(){
  ll n; scanf("%lld",&n);
  if(n==1){ printf("Not Prime\n"); return 0; }
  if(isp(n)){ printf("Prime\n"); return 0; }
  int ld=(int)(n%10);
  if(ld%2==0||ld==5){ printf("Not Prime\n"); return 0; }
  ll s=0; for(ll t=n;t>0;t/=10) s+=t%10;
  if(s%3==0){ printf("Not Prime\n"); return 0; }
  printf("Prime\n");
}
