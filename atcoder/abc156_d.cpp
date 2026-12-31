#include <cstdio>
const long long MOD=1000000007LL;
long long pw(long long b,long long e){ long long r=1; b%=MOD; while(e){ if(e&1) r=r*b%MOD; b=b*b%MOD; e>>=1;} return r; }
long long comb(long long n,long long k){ if(k<0) return 0; long long num=1,den=1;
 for(long long i=0;i<k;i++){ num=num*((n-i)%MOD)%MOD; den=den*((i+1)%MOD)%MOD; }
 return num*pw(den,MOD-2)%MOD; }
int main(){ long long n,a,b; if(scanf("%lld %lld %lld",&n,&a,&b)!=3) return 0;
 long long ans=(pw(2,n)-1+MOD)%MOD;
 ans=(ans-comb(n,a)+MOD)%MOD;
 ans=(ans-comb(n,b)+MOD)%MOD;
 printf("%lld\n",ans); return 0;}
