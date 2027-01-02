#include <cstdio>
int main(){int n,s;scanf("%d %d",&n,&s);long long ans=0;for(int a=1;a<=n;a++){int hi=s-a;if(hi<1)continue;if(hi>n)hi=n;ans+=hi;}printf("%lld\n",ans);return 0;}
