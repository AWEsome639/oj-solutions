#include <cstdio>
int main(){ long long N,M; if(scanf("%lld %lld",&N,&M)!=2) return 0;
 long long best=1;
 for(long long d=1;d*d<=M;d++){ if(M%d) continue;
  long long other=M/d;
  if(other>=N && d>best) best=d;
  if(d>=N && other>best) best=other;
 }
 printf("%lld\n",best); return 0;}
