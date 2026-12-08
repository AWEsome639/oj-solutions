#include <cstdio>
int main(){int M,S,T;if(scanf("%d %d %d",&M,&S,&T)!=3)return 0;
long long flash=0,run=0;
for(int t=1;t<=T;t++){
 if(M>=10){M-=10;flash+=60;}
 else M+=4;
 run+=17;
 if(run<flash)run=flash;
 if(run>=S){printf("Yes\n%d\n",t);return 0;}}
printf("No\n%lld\n",run);return 0;}
