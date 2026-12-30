#include <cstdio>
typedef long long ll;
int main(){
  ll n,a,b; scanf("%lld %lld %lld",&n,&a,&b);
  ll lo=a*(n-1)+b, hi=b*(n-1)+a;
  if(hi<lo) printf("0\n"); else printf("%lld\n", hi-lo+1);
}
