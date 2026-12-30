#include <cstdio>
int main(){int a,b;if(scanf("%d %d",&a,&b)!=2) return 0;
 if(a+b==15) printf("+\n"); else if(a*b==15) printf("*\n"); else printf("x\n");}
