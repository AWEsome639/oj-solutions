#include <cstdio>
int main(){int N;scanf("%d",&N);int v=2025-N;for(int i=1;i<=9;i++)for(int j=1;j<=9;j++)if(i*j==v)printf("%d x %d\n",i,j);return 0;}
