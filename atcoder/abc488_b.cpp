#include <cstdio>
int main(){char s[128];scanf("%127s",s);bool used[256]={0};
for(int i=0;s[i];i++){if(!used[(unsigned char)s[i]]){putchar(s[i]);used[(unsigned char)s[i]]=true;}}
putchar('\n');return 0;}
