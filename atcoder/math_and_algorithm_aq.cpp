#include <cstdio>
int main(){long long a,b;scanf("%lld %lld",&a,&b);const long long M=1000000007;long long r=1;a%=M;while(b){if(b&1)r=r*a%M;a=a*a%M;b>>=1;}printf("%lld\n",r);return 0;}
