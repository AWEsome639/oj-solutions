#include <cstdio>
int main(){int n;scanf("%d",&n);long long ans=0,run=0,prev=-1;for(int i=0;i<n;i++){long long x;scanf("%lld",&x);if(i>0&&x>prev)run++;else run=1;ans+=run;prev=x;}printf("%lld\n",ans);return 0;}
