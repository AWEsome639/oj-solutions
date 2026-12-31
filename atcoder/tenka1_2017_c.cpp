#include <cstdio>
int main(){long long N;if(scanf("%lld",&N)!=1)return 0;
for(long long h=1;h<=3500;h++)for(long long n=1;n<=3500;n++){
  long long den=4*h*n-N*(n+h);
  if(den<=0)continue;
  long long num=h*n*N;
  if(num%den)continue;
  long long w=num/den;
  if(w>=1&&w<=3500){printf("%lld %lld %lld\n",h,n,w);return 0;}
}
return 0;}