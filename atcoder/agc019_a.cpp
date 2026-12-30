#include <cstdio>
#include <algorithm>
int main(){long long q,h,s,d,n;if(scanf("%lld %lld %lld %lld %lld",&q,&h,&s,&d,&n)!=5)return 0;
long long p1=q,p2=std::min(2*q,h),p4=std::min(2*p2,s),p8=std::min(2*p4,d);
long long total=4*n; long long ans=0;
ans+=(total/8)*p8; total%=8;
ans+=(total/4)*p4; total%=4;
ans+=(total/2)*p2; total%=2;
ans+=total*p1;
printf("%lld\n",ans);return 0;}
