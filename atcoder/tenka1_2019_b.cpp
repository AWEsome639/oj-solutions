#include <cstdio>
int main(){int n,k;char s[32];scanf("%d %s %d",&n,s,&k);char c=s[k-1];
for(int i=0;i<n;i++)if(s[i]!=c)s[i]='*';printf("%s\n",s);}
