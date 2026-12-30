#include <cstdio>
int main(){
  long long N; if(scanf("%lld",&N)!=1) return 0;
  const long long MOD=1000000007LL;
  long long f=1;
  for(long long i=2;i<=N-1;i++) f=f*i%MOD;
  printf("%lld\n", f*f%MOD);
  return 0;
}
