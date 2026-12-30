#include <cstdio>
int p[100005];
int main(){int n;if(scanf("%d",&n)!=1)return 0;for(int i=1;i<=n;i++)scanf("%d",&p[i]);long long ans=0;int run=0;for(int i=1;i<=n;i++){if(p[i]==i)run++;else{if(run){ans+=(run+1)/2;run=0;}}}if(run)ans+=(run+1)/2;printf("%lld\n",ans);return 0;}
