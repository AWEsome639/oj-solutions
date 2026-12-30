#include <cstdio>
#include <cstring>
int main(){int h,w;scanf("%d %d",&h,&w);char s[16];
for(int i=1;i<=h;i++)for(int j=1;j<=w;j++){scanf("%s",s);if(strcmp(s,"snuke")==0)printf("%c%d\n",'A'+j-1,i);}}
