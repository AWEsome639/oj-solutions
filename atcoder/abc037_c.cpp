#include <cstdio>
int main(){int n,k;scanf("%d %d",&n,&k);static long long pre[100005];for(int i=1;i<=n;i++){long long x;scanf("%lld",&x);pre[i]=pre[i-1]+x;}long long ans=0;for(int i=0;i+k<=n;i++)ans+=pre[i+k]-pre[i];printf("%lld\n",ans);return 0;}
