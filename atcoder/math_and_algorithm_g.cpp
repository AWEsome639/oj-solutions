#include <cstdio>
long long g(long long a,long long b){while(b){long long t=a%b;a=b;b=t;}return a;}
int main(){long long n,x,y;scanf("%lld %lld %lld",&n,&x,&y);long long l=x/g(x,y)*y;printf("%lld\n",n/x+n/y-n/l);return 0;}
