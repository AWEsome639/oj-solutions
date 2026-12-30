#include <cstdio>
int main(){long long n,p;if(scanf("%lld %lld",&n,&p)!=2)return 0;long long MOD=1000000007LL;
long long base=((p-2)%MOD+MOD)%MOD;long long r=1;unsigned long long e=(unsigned long long)(n-1);
long long b=base;while(e){if(e&1)r=r*b%MOD;b=b*b%MOD;e>>=1;}
long long first=((p-1)%MOD+MOD)%MOD;printf("%lld\n",r*first%MOD);return 0;}
