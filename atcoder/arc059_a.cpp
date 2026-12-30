#include <cstdio>
int main(){int n;scanf("%d",&n);int a[105];for(int i=0;i<n;i++)scanf("%d",&a[i]);long long best=-1;for(int x=-100;x<=100;x++){long long s=0;for(int i=0;i<n;i++){long long d=a[i]-x;s+=d*d;}if(best<0||s<best)best=s;}printf("%lld\n",best);return 0;}
