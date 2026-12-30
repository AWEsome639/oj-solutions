#include <cstdio>
int main(){int n,a[128];scanf("%d",&n);long long s=0;for(int i=0;i<n;i++){scanf("%d",&a[i]);s+=a[i];}
int best=0;long long bd=-1;
for(int i=0;i<n;i++){long long d=(long long)a[i]*n-s;if(d<0)d=-d;if(bd<0||d<bd){bd=d;best=i;}}
printf("%d\n",best);}
