#include <cstdio>
#include <cstring>
int main(){int n;scanf("%d",&n);char s[200];scanf("%199s",s);int c=0;
for(int i=0;i<n;i++){if(s[i]!='x')continue;int l=(i==0)||s[i-1]=='x';int r=(i==n-1)||s[i+1]=='x';if(l&&r)c++;}
printf("%d\n",c);return 0;}
