#include <cstdio>
int main(){long long N;if(scanf("%lld",&N)!=1)return 0;
long long ans=0,rep=0;
for(int k=1;k<=16;k++){rep=rep*10+1;
 for(int L=k;L<=16;L++){
  long long p=rep;for(int t=k;t<L;t++)p*=10;
  long long block=1;for(int t=k;t<L;t++)block*=10;
  long long lo=p,hi=p+block-1;
  if(lo>N)break;
  long long up=hi<N?hi:N;
  ans+=up-lo+1;}}
printf("%lld\n",ans);
return 0;}
