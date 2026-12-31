#include <cstdio>
#include <algorithm>
int main(){int n;if(scanf("%d",&n)!=1)return 0;
long long mx1=-4000000000000000000LL,mn1=4000000000000000000LL,mx2=mx1,mn2=mn1;
for(int i=0;i<n;i++){long long x,y;scanf("%lld %lld",&x,&y);
mx1=std::max(mx1,x+y);mn1=std::min(mn1,x+y);mx2=std::max(mx2,x-y);mn2=std::min(mn2,x-y);}
printf("%lld\n",std::max(mx1-mn1,mx2-mn2));return 0;}
