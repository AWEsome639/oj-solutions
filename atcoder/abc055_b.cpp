#include <cstdio>
int main(){long long n;if(scanf("%lld",&n)!=1)return 0;long long r=1;const long long M=1000000007;
 for(long long i=1;i<=n;i++)r=r*i%M;printf("%lld\n",r);return 0;}
