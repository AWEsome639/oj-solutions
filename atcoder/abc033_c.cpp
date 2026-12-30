#include <cstdio>
#include <cstring>
char s[100005];
int main(){if(scanf("%s",s)!=1)return 0;int n=strlen(s);int ans=0;int i=0;
while(i<n){int j=i;bool zero=false;while(j<n&&s[j]!='+'){if(s[j]=='0')zero=true;j++;}
 if(!zero)ans++;i=j+1;}
printf("%d\n",ans);return 0;}
