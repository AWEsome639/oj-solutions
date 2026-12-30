#include <cstdio>
int main(){int deg[8]={0};for(int i=0;i<3;i++){int x,y;scanf("%d %d",&x,&y);deg[x]++;deg[y]++;}
int ok=1;for(int i=1;i<=4;i++)if(deg[i]>2)ok=0;printf("%s\n",ok?"YES":"NO");}
