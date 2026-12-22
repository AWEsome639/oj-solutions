#include <cstdio>
int main(){int a,b;while(scanf("%d %d",&a,&b)==2){int x=a,y=b;while(y){int t=x%y;x=y;y=t;}printf("%d\n",x);}return 0;}
