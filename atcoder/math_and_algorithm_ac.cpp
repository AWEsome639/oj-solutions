#include <cstdio>
int main(){int n;scanf("%d",&n);long long take=0,skip=0;for(int i=0;i<n;i++){long long a;scanf("%lld",&a);long long nt=skip+a;long long ns=(take>skip?take:skip);take=nt;skip=ns;}printf("%lld\n",take>skip?take:skip);return 0;}
