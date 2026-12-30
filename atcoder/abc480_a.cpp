#include <cstdio>
int main(){char g[2][4];scanf("%3s %3s",g[0],g[1]);
int ra=-1,ca=-1,rd=-1,cd=-1;
for(int i=0;i<2;i++)for(int j=0;j<2;j++){if(g[i][j]=='A'){ra=i;ca=j;}if(g[i][j]=='D'){rd=i;cd=j;}}
int d=(ra>rd?ra-rd:rd-ra)+(ca>cd?ca-cd:cd-ca);
printf("%s\n",d==1?"Yes":"No");return 0;}
