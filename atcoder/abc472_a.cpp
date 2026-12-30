#include <cstdio>
int main(){char s[128];scanf("%127s",s);for(int i=0;s[i];i++)putchar(s[i]=='A'?'A':'.');putchar('\n');return 0;}
