#include <cstdio>
const long long MOD=1000000007LL;
long long pw(long long b,long long e){ long long r=1; b%=MOD; while(e){ if(e&1) r=r*b%MOD; b=b*b%MOD; e>>=1;} return r; }
int main(){ long long X,Y; if(scanf("%lld %lld",&X,&Y)!=2) return 0;
 if((X+Y)%3!=0){ printf("0\n"); return 0; }
 long long p=(2*Y-X)/3, q=(2*X-Y)/3;
 if(p<0||q<0){ printf("0\n"); return 0; }
 if(2*Y-X<0 || (2*Y-X)%3!=0){ printf("0\n"); return 0; }
 if(2*X-Y<0 || (2*X-Y)%3!=0){ printf("0\n"); return 0; }
 long long n=p+q; long long num=1, den=1;
 long long k=(p<q?p:q);
 for(long long i=0;i<k;i++){ num=num*((n-i)%MOD)%MOD; den=den*((i+1)%MOD)%MOD; }
 printf("%lld\n", num*pw(den,MOD-2)%MOD); return 0;}
