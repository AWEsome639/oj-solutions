#include <cstdio>
int main(){int n;if(scanf("%d",&n)!=1)return 0;char s[250005];if(scanf("%s",s)!=1)return 0;
long long ans=0,run=0;
for(int i=0;i<n-1;i++){if(s[i]=='>')run++;else{ans+=run*(run+1)/2;run=0;}}
ans+=run*(run+1)/2;printf("%lld\n",ans);return 0;}
