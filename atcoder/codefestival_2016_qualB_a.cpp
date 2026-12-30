#include <cstdio>
#include <cstring>
int main(){char s[32];scanf("%s",s);const char*t="CODEFESTIVAL2016";int c=0;
for(int i=0;i<16;i++)if(s[i]!=t[i])c++;printf("%d\n",c);}
