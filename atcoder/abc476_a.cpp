#include <cstdio>
#include <cstring>
int main(){char s[64];scanf("%63s",s);int L=strlen(s);printf("%s%s\n",s,s[L-1]=='e'?"r":"er");return 0;}
