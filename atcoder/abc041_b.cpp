#include <cstdio>
int main(){long long a,b,c;if(scanf("%lld %lld %lld",&a,&b,&c)!=3)return 0;const long long M=1000000007;
 printf("%lld\n",a%M*(b%M)%M*(c%M)%M);return 0;}
