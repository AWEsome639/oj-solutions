#include <cstdio>
int main(){const long long MOD=1000000007;long long n,r;scanf("%lld %lld",&n,&r);long long num=1,den=1;for(long long i=0;i<r;i++){num=num*((n-i)%MOD)%MOD;den=den*((i+1)%MOD)%MOD;}
long long e=MOD-2,pw=den,res=1;while(e){if(e&1)res=res*pw%MOD;pw=pw*pw%MOD;e>>=1;}
printf("%lld\n",num*res%MOD);return 0;}
