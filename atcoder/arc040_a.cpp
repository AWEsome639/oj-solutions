#include <cstdio>
int main(){int n;if(scanf("%d",&n)!=1)return 0;char s[128];long long r=0,b=0;
for(int i=0;i<n;i++){scanf("%s",s);for(char*p=s;*p;p++){if(*p=='R')r++;else if(*p=='B')b++;}}
if(r>b)printf("TAKAHASHI\n");else if(b>r)printf("AOKI\n");else printf("DRAW\n");return 0;}
