#include <cstdio>
int main(){long long n,a,b;if(scanf("%lld %lld %lld",&n,&a,&b)!=3)return 0;
if(n<a){printf("0\n");return 0;}
long long bb=a<b?a:b;
long long q=n/a,t=n%a;
long long lim=bb-1;
long long extra=t<lim?t:lim;
printf("%lld\n",q*bb+extra-lim);return 0;}
