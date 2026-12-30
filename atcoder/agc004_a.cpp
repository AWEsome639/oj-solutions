#include <cstdio>
typedef long long ll;
int main(){
  ll a,b,c; scanf("%lld %lld %lld",&a,&b,&c);
  if(a%2==0||b%2==0||c%2==0){ printf("0\n"); return 0; }
  ll best=a*b;
  ll t=a*c; if(t<best) best=t;
  t=b*c; if(t<best) best=t;
  printf("%lld\n",best);
}
