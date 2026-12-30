#include <cstdio>
#include <vector>
#include <algorithm>
int main(){int n;char s[200005];if(scanf("%d %s",&n,s)!=2)return 0;
std::vector<int> pw(n+1,0), sr(n+1,0);
for(int i=1;i<=n;i++) pw[i]=pw[i-1]+(s[i-1]=='W');
for(int i=n-1;i>=0;i--) sr[i]=sr[i+1]+(s[i]=='R');
int ans=1<<30;
for(int i=0;i<=n;i++) ans=std::min(ans,std::max(pw[i],sr[i]));
printf("%d\n",ans);return 0;}
