#include <cstdio>
int main(){long long N;scanf("%lld",&N);
 long long ans=0;
 for(long long d=1;d<=N;d++){
  long long m=N/d;
  ans+=d*(m*(m+1)/2);
 }
 printf("%lld\n",ans);return 0;}
