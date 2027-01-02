#include <cstdio>
int main(){int n;scanf("%d",&n);static long long a[200005];for(int i=0;i<n;i++)scanf("%lld",&a[i]);long long pre=0,ans=0;for(int i=0;i<n;i++){ans+=a[i]*i-pre;pre+=a[i];}printf("%lld\n",ans);return 0;}
