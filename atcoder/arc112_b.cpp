#include <cstdio>
int main(){long long B,C;if(scanf("%lld %lld",&B,&C)!=2)return 0;
long long lo1=B-C/2, hi1=B+(C>=2?(C-2)/2:0);
long long t1=C/2, t2=(C>=2?(C-2)/2:0);
if(C<2&&C>=1)hi1=B;
if(C==0)hi1=B;
long long lo2=-B-((C-1)/2), hi2=-B+((C-1)/2);
long long A1=hi1-lo1+1;
long long A2=hi2-lo2+1;
long long ov=0;
long long l=lo1>lo2?lo1:lo2;
long long h=hi1<hi2?hi1:hi2;
if(h>=l)ov=h-l+1;
printf("%lld\n",A1+A2-ov);
return 0;}
