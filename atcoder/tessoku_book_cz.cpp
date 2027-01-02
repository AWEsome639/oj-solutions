#include <cstdio>
long long g(long long a,long long b){while(b){long long t=a%b;a=b;b=t;}return a;}
int main(){long long a,b;scanf("%lld %lld",&a,&b);printf("%lld\n",a/g(a,b)*b);return 0;}
