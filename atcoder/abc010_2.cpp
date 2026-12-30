#include <cstdio>
int main(){int n;scanf("%d",&n);long long ans=0;for(int i=0;i<n;i++){int a;scanf("%d",&a);while(!(a%2==1&&a%3!=2)){a--;ans++;}}printf("%lld\n",ans);return 0;}
