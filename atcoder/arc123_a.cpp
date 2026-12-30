#include <cstdio>
#include <algorithm>
int main(){long long a1,a2,a3;if(scanf("%lld %lld %lld",&a1,&a2,&a3)!=3)return 0;
long long d1=a2-a1,d2=a3-a1;
long long half = (d2>=0)? (d2+1)/2 : d2/2; /* ceil(d2/2) */
long long p=std::max(d1,half); if(p<0&&half<0)p=std::max(d1,half);
printf("%lld\n",3*p-d1-d2);return 0;}
