#include <cstdio>
#include <cstring>
char s[100005];
int main(){if(scanf("%s",s)!=1)return 0;int n=strlen(s);int ans=0;for(int i=0;i+1<n;i++)if(s[i]!=s[i+1])ans++;printf("%d\n",ans);return 0;}
