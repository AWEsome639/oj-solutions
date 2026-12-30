#include <cstdio>
#include <algorithm>
int main(){int n;if(scanf("%d",&n)!=1)return 0;
int t[4];for(int i=0;i<n;i++)scanf("%d",&t[i]);
int ans=1<<30;
for(int m=0;m<(1<<n);m++){int a=0,b=0;for(int i=0;i<n;i++){if(m>>i&1)a+=t[i];else b+=t[i];}ans=std::min(ans,std::max(a,b));}
printf("%d\n",ans);return 0;}
