#include <cstdio>
#include <cstring>
int main(){char s[32];if(scanf("%s",s)!=1)return 0;int n=strlen(s);
 int sum=0;for(int i=0;i<n;i++)sum+=s[i]-'0';
 int alt=(s[0]-'0'-1)+9*(n-1);
 printf("%d\n",sum>alt?sum:alt);return 0;}
