#include <cstdio>
int main(){
  int T; if(scanf("%d",&T)!=1) return 0;
  while(T--){
    long long n; scanf("%lld",&n);
    long long ans;
    if(n==0) ans=1;
    else if(n&1LL) ans=0;
    else if(n==2) ans=33;
    else ans = 7*n*n + 4*n + 1;
    printf("%lld\n", ans);
  }
  return 0;
}
