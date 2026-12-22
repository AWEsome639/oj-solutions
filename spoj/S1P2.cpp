#include <cstdio>
#include <cstring>
int main(){char s[32];while(scanf("%s",s)==1){int n=strlen(s);for(int i=n-1;i>=0;i--)putchar(s[i]);putchar('\n');}return 0;}
