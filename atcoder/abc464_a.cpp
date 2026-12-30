#include <cstdio>
int main(){char s[128];scanf("%127s",s);int e=0,w=0;for(int i=0;s[i];i++){if(s[i]=='E')e++;else w++;}
printf("%s\n",e>w?"East":"West");return 0;}
