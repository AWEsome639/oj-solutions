#include <cstdio>
int main(){int n;if(scanf("%d",&n)!=1)return 0;long long a[200005];long long x=0;
for(int i=0;i<n;i++){scanf("%lld",&a[i]);x^=a[i];}
for(int i=0;i<n;i++)printf("%lld%c",a[i]^x,i+1==n?'\n':' ');
return 0;}
