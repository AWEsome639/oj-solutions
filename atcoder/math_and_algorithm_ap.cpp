#include <cstdio>
int main(){int n;scanf("%d",&n);const long long M=1000000007;long long a=1,b=1;for(int i=3;i<=n;i++){long long c=(a+b)%M;a=b;b=c;}printf("%lld\n",b);return 0;}
