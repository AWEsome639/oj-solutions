#include <cstdio>
#include <cstring>
int main(){static char s[12];if(scanf("%s",s)!=1)return 0;int n=strlen(s);
long long ans=0;
for(int mask=0;mask<(1<<(n-1));mask++){
  long long cur=0,tot=0;
  for(int i=0;i<n;i++){cur=cur*10+(s[i]-'0');
    if(i==n-1||(mask>>i&1)){tot+=cur;cur=0;}}
  ans+=tot;
}
printf("%lld\n",ans);return 0;}
