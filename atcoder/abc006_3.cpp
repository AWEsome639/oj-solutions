#include <cstdio>
int main(){long long N,M;if(scanf("%lld %lld",&N,&M)!=2)return 0;
for(long long b=0;b<=N;b++){
  long long rest=M-2*N-b; // = 2c
  if(rest<0)break;
  if(rest%2)continue;
  long long c=rest/2;
  if(b+c>N)continue;
  long long a=N-b-c;
  printf("%lld %lld %lld\n",a,b,c);return 0;
}
printf("-1 -1 -1\n");return 0;}