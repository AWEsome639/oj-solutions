#include <cstdio>
const long long MOD=1000000007;
int main(){long long N,K;scanf("%lld %lld",&N,&K);
 long long ans=0;
 for(long long k=K;k<=N+1;k++){
  long long top=(N-k+1+N)*k/2;
  long long bot=(0+k-1)*k/2;
  ans=(ans+(top-bot+1)%MOD)%MOD;
 }
 ans%=MOD;if(ans<0)ans+=MOD;
 printf("%lld\n",ans);return 0;}
