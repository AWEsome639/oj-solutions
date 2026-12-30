#include <cstdio>
int main(){int n;char s[30005];if(scanf("%d %s",&n,s)!=2)return 0;
int ans=0;
for(int a=0;a<10;a++)for(int b=0;b<10;b++)for(int c=0;c<10;c++){
 int st=0;char want[3]={(char)('0'+a),(char)('0'+b),(char)('0'+c)};
 for(int i=0;i<n&&st<3;i++)if(s[i]==want[st])st++;
 if(st==3)ans++;}
printf("%d\n",ans);
return 0;}
