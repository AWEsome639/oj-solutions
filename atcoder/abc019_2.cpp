#include <cstdio>
#include <cstring>
int main(){char s[1005];if(scanf("%s",s)!=1)return 0;
int n=strlen(s);int i=0;
while(i<n){int j=i;while(j<n&&s[j]==s[i])j++; printf("%c%d",s[i],j-i); i=j;}
printf("\n");return 0;}
