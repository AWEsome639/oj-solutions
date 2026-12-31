#include <cstdio>
#include <cstring>
#include <algorithm>
int main(){int n,k;static char s[100005];
if(scanf("%d %d %s",&n,&k,s)!=3)return 0;
int eq=0;for(int i=0;i+1<n;i++)if(s[i]==s[i+1])eq++;
int ans=std::min(n-1,eq+2*k);printf("%d\n",ans);return 0;}
