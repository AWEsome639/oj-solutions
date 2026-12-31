#include <cstdio>
int main(){long long N,K;if(scanf("%lld %lld",&N,&K)!=2)return 0;
if(K==0){printf("%lld\n",N*N);return 0;}
long long ans=0;
for(long long b=1;b<=N;b++){
  long long cyc=N/b;long long rem=N%b;
  ans+=cyc*(b-K>0?b-K:0);
  if(rem>=K)ans+=rem-K+1;
}
printf("%lld\n",ans);return 0;}