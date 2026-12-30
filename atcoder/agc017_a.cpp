#include <cstdio>
int main(){int n,p;if(scanf("%d %d",&n,&p)!=2)return 0;
int o=0;
for(int i=0;i<n;i++){int a;scanf("%d",&a);if(a%2)o++;}
long long ans;
if(o==0)ans=(p==0)?(1LL<<n):0;
else ans=(1LL<<(n-1));
printf("%lld\n",ans);
return 0;}
