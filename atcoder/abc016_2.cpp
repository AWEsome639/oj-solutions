#include <cstdio>
int main(){int a,b,c;if(scanf("%d %d %d",&a,&b,&c)!=3)return 0;
bool plus=(a+b==c), minus=(a-b==c);
if(plus&&minus) printf("?\n");
else if(plus) printf("+\n");
else if(minus) printf("-\n");
else printf("!\n");
return 0;}
