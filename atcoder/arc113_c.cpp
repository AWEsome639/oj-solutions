#include <cstdio>
int main(){char s[200005];if(scanf("%s",s)!=1)return 0;
int n=0;while(s[n])n++;
if(n<3){printf("0\n");return 0;}
long long cnt[26]={0};long long tot=1,ans=0;
cnt[s[n-1]-'a']=1;
for(int i=n-2;i>=0;i--){
 if(s[i]==s[i+1]){
  ans+=tot-cnt[s[i]-'a'];
  for(int c=0;c<26;c++)cnt[c]=0;
  cnt[s[i]-'a']=tot;
 }
 cnt[s[i]-'a']++;tot++;
}
printf("%lld\n",ans);
return 0;}
