#include <cstdio>
#include <cstring>
const long long MOD=1000000007;
int main(){int n;scanf("%d",&n);char s[100005];scanf("%s",s);
 long long cnt[26]={0};for(int i=0;i<n;i++)cnt[s[i]-'a']++;
 long long ans=1;for(int c=0;c<26;c++)ans=ans*((cnt[c]+1)%MOD)%MOD;
 ans=(ans-1+MOD)%MOD;printf("%lld\n",ans);return 0;}
