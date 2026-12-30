#include <cstdio>
int main(){long long x,y;if(scanf("%lld %lld",&x,&y)!=2)return 0;
long long INF=4000000000LL,best=INF;
if(y>=x&&y-x<best)best=y-x;
if(-y>=x){long long t=x+y;if(t<0)t=-t;if(t+1<best)best=t+1;}
if(y>=-x&&x+y+1<best)best=x+y+1;
if(-y>=-x){long long t=y-x;if(t<0)t=-t;if(t+2<best)best=t+2;}
printf("%lld\n",best);return 0;}
