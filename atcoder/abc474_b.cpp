#include <cstdio>
int main(){int n;scanf("%d",&n);int prev=-1,ok=1;
for(int i=0;i<n;i++){int p;scanf("%d",&p);int g=(p-1)/10;if(g<prev)ok=0;prev=g;}
printf("%s\n",ok?"Yes":"No");return 0;}
