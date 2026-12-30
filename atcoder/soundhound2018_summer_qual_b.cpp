#include <cstdio>
#include <cstring>
int main(){char s[1100];int w;scanf("%s %d",s,&w);int n=strlen(s);
for(int i=0;i<n;i+=w)putchar(s[i]);printf("\n");}
