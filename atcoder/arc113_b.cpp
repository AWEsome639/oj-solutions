#include <cstdio>
typedef long long ll;
ll pw(ll b,ll e,ll m){ ll r=1%m; b%=m; while(e>0){ if(e&1) r=r*b%m; b=b*b%m; e>>=1; } return r; }
int main(){
  ll a,b,c; scanf("%lld %lld %lld",&a,&b,&c);
  int d=(int)(a%10);
  ll e=pw(b,c,4); if(e==0) e=4;
  ll r=1; for(ll i=0;i<e;i++) r=r*d%10;
  printf("%lld\n",r);
}
