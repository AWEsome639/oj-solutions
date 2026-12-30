#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
int main(){int n,K;scanf("%d %d",&n,&K);char s[2005];scanf("%s",s);
 int ans=n;
 for(int p=1;p<=n;p++){if(n%p)continue;
  int cost=0;
  for(int r=0;r<p;r++){
   int cnt[26]={0};int tot=0;
   for(int i=r;i<n;i+=p){cnt[s[i]-'a']++;tot++;}
   int mx=0;for(int c=0;c<26;c++)mx=max(mx,cnt[c]);
   cost+=tot-mx;
  }
  if(cost<=K){ans=p;break;}
 }
 printf("%d\n",ans);return 0;}
