#include <cstdio>
int main(){long long N;scanf("%lld",&N);
 long long k=1;while(k*(k+1)/2<N)k++;
 long long T=k*(k+1)/2,skip=T-N;
 for(long long i=1;i<=k;i++)if(i!=skip)printf("%lld\n",i);
 return 0;}
