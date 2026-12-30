#include <cstdio>
#include <cstring>
int main(){char s[8],t[8],u[8];scanf("%7s %7s %7s",s,t,u);
printf("%s\n",(strchr(s,u[0])&&strchr(t,u[1]))?"Yes":"No");return 0;}
