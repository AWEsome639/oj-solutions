#include <cstdio>
int main(){int n;scanf("%d",&n);bool ok=(n%3==0)||(n==3);
if(n>=1&&n<10&&n==3)ok=true;
printf("%s\n",ok?"YES":"NO");return 0;}
