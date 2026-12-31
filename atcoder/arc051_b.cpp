#include <cstdio>
int main(){ int k; if(scanf("%d",&k)!=1) return 0;
 long long f1=1,f2=1;
 for(int i=3;i<=k+2;i++){ long long t=f1+f2; f1=f2; f2=t; }
 // f2 = F(k+2), f1 = F(k+1)
 printf("%lld %lld\n", f2, f1); return 0;}
