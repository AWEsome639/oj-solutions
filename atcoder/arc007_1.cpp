#include <cstdio>
int main(){char x[4],s[1024];if(scanf("%s %s",x,s)!=2)return 0;char c=x[0];
for(char*p=s;*p;p++)if(*p!=c)putchar(*p);putchar('\n');return 0;}
