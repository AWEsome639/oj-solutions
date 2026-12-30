#include <cstdio>
int main(){int k;scanf("%d",&k);int mn=100;bool has9=false;
for(int i=0;i<k;i++){int x;scanf("%d",&x);if(x==9)has9=true;if(x<mn)mn=x;}
if(!has9)printf("-1\n");else printf("%d\n",mn);return 0;}
