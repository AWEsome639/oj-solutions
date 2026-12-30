#include <cstdio>
int main(){char s[100005];if(scanf("%s",s)!=1)return 0;
int c[3]={0,0,0};
for(int i=0;s[i];i++)c[s[i]-'a']++;
int mx=c[0],mn=c[0];
for(int i=1;i<3;i++){if(c[i]>mx)mx=c[i];if(c[i]<mn)mn=c[i];}
printf("%s\n",(mx-mn<=1)?"YES":"NO");
return 0;}
