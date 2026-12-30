#include <cstdio>
#include <cstring>
int main(){char s[1005];if(scanf("%s",s)!=1)return 0;int n=strlen(s);
for(int i=0;i<n/2;i++){char x=s[i],y=s[n-1-i];if(x!='*'&&y!='*'&&x!=y){printf("NO\n");return 0;}}
printf("YES\n");return 0;}
