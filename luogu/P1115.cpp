#include <cstdio>
#include <algorithm>
int main(){int n;if(scanf("%d",&n)!=1)return 0;
long long cur=0,best=-1e18;bool start=true;
for(int i=0;i<n;i++){long long x;scanf("%lld",&x);
 if(start||cur+x<x){cur=x;start=false;}else cur+=x;
 if(cur>best)best=cur;}
printf("%lld\n",best);return 0;}
