
#include <bits/stdc++.h>
using namespace std;
int main(){long long x1,y1,r1,x2,y2,r2;if(scanf("%lld %lld %lld %lld %lld %lld",&x1,&y1,&r1,&x2,&y2,&r2)!=6)return 0;
double dx=(double)(x1-x2),dy=(double)(y1-y2);double d=sqrt(dx*dx+dy*dy);
long long s=r1+r2;long long df=llabs(r1-r2);
int ans;
if(d<df-1e-9)ans=1;else if(fabs(d-(double)df)<=1e-9)ans=2;else if(d<s-1e-9)ans=3;else if(fabs(d-(double)s)<=1e-9)ans=4;else ans=5;
printf("%d\n",ans);return 0;}
