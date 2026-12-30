#include <cstdio>
int main(){int n;scanf("%d",&n);int allneg=1;for(int i=0;i<n;i++){int x;scanf("%d",&x);if(x>=0)allneg=0;}
printf("%s\n",allneg?"Yes":"No");return 0;}
