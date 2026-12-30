#include <cstdio>
#include <cmath>
int main(){int n;scanf("%d",&n);static long long a[100005];long long m=-1;for(int i=0;i<n;i++){scanf("%lld",a+i);if(a[i]>m)m=a[i];}long long best=-1;double bd=1e18;for(int i=0;i<n;i++){if(a[i]==m)continue;double d=fabs((double)a[i]-m/2.0);if(d<bd){bd=d;best=a[i];}}printf("%lld %lld\n",m,best);return 0;}
