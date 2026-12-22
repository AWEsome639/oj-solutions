#include <cstdio>
#include <cstring>
int main(){char s[32];while(scanf("%s",s)==1){int n=strlen(s);bool ok=true;for(int i=0;i<n/2;i++)if(s[i]!=s[n-1-i])ok=false;puts(ok?"YES":"NO");}return 0;}
