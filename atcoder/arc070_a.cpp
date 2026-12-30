#include <cstdio>
int main(){long long x;if(scanf("%lld",&x)!=1)return 0;if(x<0)x=-x;long long n=0,s=0;while(s<x){n++;s+=n;}printf("%lld\n",n);return 0;}
