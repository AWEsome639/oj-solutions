#include <cstdio>
#include <cstring>
int main(){int n;scanf("%d",&n);char s[200],t[200];scanf("%199s %199s",s,t);int ok=1;
for(int i=0;i<n;i++)if(t[i]!='*'&&t[i]!=s[i])ok=0;printf("%s\n",ok?"Yes":"No");return 0;}
