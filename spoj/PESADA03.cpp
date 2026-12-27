#include <stdio.h>
#include <string.h>
char s[100005],p[100005];
int main(){int t;scanf("%s",s);scanf("%d",&t);while(t--){scanf("%s",p);char*h=strstr(s,p);printf("%d\n",h?(int)(h-s):-1);}return 0;}
