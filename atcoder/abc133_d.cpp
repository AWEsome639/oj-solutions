#include <cstdio>
int main(){int n;scanf("%d",&n);long long a[100005];for(int i=0;i<n;i++)scanf("%lld",&a[i]);
 long long x=0;for(int i=0;i<n;i++){if(i%2==0)x+=a[i];else x-=a[i];}
 long long cur=x;for(int i=0;i<n;i++){printf("%lld%c",cur,i==n-1?'\n':' ');cur=2*a[i]-cur;}
 return 0;}
