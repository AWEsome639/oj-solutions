#include <cstdio>
#include <cstring>
int main(){char s[32];scanf("%31s",s);int c=0;for(int i=0;s[i];i++)if(s[i]=='o')c++;
printf("%s\n",c%2?"odd":"even");return 0;}
