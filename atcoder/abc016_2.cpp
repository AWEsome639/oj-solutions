#include <cstdio>
int main(){int a,b,c;if(scanf("%d %d %d",&a,&b,&c)!=3)return 0;
 bool p=(a+b==c), m=(a-b==c);
 if(p&&m)puts("?");else if(p)puts("+");else if(m)puts("-");else puts("!");return 0;}
