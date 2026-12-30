#include <cstdio>
#include <cstring>
int main(){char s[105];if(scanf("%s",s)!=1)return 0;const char*t="ict";int k=0;int n=strlen(s);
 for(int i=0;i<n&&k<3;i++){char c=s[i];if(c>='A'&&c<='Z')c=c-'A'+'a';if(c==t[k])k++;}
 printf("%s\n",k==3?"YES":"NO");return 0;}
