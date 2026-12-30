#include <cstdio>
#include <algorithm>
using namespace std;
int main(){
  int t; if(scanf("%d",&t)!=1) return 0;
  while(t-->0){
    long long n,k,L,W; scanf("%lld %lld %lld %lld",&n,&k,&L,&W);
    long long best=-1;
    if(n<=2){ best = (n==1? 0 : L); }
    for(long long r=1;r<=n;r++){
      long long core = min(n, r*k);
      long long extras = n-core;
      if(extras<0) extras=0;
      if(extras>core) continue;
      long long c = (r-1)+extras;
      if(c > n/2) continue;
      if(2*(r-1)+extras > core) continue;
      long long cost = L*c + W*r;
      if(best<0||cost<best) best=cost;
    }
    printf("%lld\n", best);
  }
  return 0;
}
