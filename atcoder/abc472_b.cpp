#include <cstdio>
int main(){int n;scanf("%d",&n);long long a[128];long long tot=0;
for(int i=0;i<n;i++){scanf("%lld",&a[i]);tot+=a[i];}
long long cur=0,best=-1;
for(int i=0;i<n-1;i++){cur+=a[i];long long d=cur*2-tot;if(d<0)d=-d;if(best<0||d<best)best=d;}
printf("%lld\n",best);return 0;}
