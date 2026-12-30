#include <cstdio>
#include <cstring>
int main(){char s[64];scanf("%s",s);int n=strlen(s),c=0;for(int i=0;i+3<n;i++)if(s[i]=='Z'&&s[i+1]=='O'&&s[i+2]=='N'&&s[i+3]=='e')c++;printf("%d\n",c);}
