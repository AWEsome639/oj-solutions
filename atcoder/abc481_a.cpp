#include <cstdio>
int main(){int a,b;scanf("%d %d",&a,&b);int s=a+b;int d=0;while(s){d++;s/=10;}printf("%d\n",d);return 0;}
