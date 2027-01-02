#include <cstdio>
int main(){long long a,b;scanf("%lld %lld",&a,&b);while(b){long long t=a%b;a=b;b=t;}printf("%lld\n",a);return 0;}
