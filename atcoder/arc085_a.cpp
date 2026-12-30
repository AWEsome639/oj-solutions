#include <cstdio>
int main(){long long n,m;if(scanf("%lld %lld",&n,&m)!=2)return 0;
long long v=1900*m+100*(n-m);printf("%lld\n",v*(1LL<<m));return 0;}
