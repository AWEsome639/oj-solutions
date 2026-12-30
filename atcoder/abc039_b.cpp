#include <cstdio>
#include <cmath>
int main(){long long x;if(scanf("%lld",&x)!=1)return 0;long long n=(long long)(sqrt(sqrt((double)x))+0.5);while(n*n*n*n<x)n++;while(n>0&&n*n*n*n>x)n--;printf("%lld\n",n);return 0;}
