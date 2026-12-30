#include <cstdio>
int main(){long long a,k;if(scanf("%lld %lld",&a,&k)!=2)return 0;
const long long goal=2000000000000LL;
if(a>=goal){ printf("0\n"); return 0; }
if(k==0){ printf("%lld\n",goal-a); return 0; }
long long days=0;
while(a<goal){ a=a+1+k*a; days++; }
printf("%lld\n",days);return 0;}
