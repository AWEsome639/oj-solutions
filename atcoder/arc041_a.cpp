#include <cstdio>
int main(){
  long long x,y,k; scanf("%lld %lld %lld",&x,&y,&k);
  long long ans = (k<=y)? x+k : x+2*y-k;
  printf("%lld\n",ans);
  return 0;
}
