#include <cstdio>
int main(){static char s[200005];if(scanf("%s",s)!=1)return 0;
int n=0;while(s[n])n++;
long long ans=0;long long cnt=0;
for(int i=n-1;i>=0;i--){
  if(s[i]=='C'){if(i>0&&s[i-1]=='B'){cnt++;i--;continue;}else{cnt=0;continue;}}
  else if(s[i]=='B'){cnt=0;continue;}
  else {ans+=cnt;}
}
printf("%lld\n",ans);return 0;}
