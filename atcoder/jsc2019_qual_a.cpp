#include <cstdio>
int main(){int m,d;if(scanf("%d %d",&m,&d)!=2) return 0;
 int c=0;
 for(int a=2;a<=9;a++)for(int b=2;b<=9;b++){
  if(a*b<=m&&10*b+a<=d) c++;
 }
 printf("%d\n",c);}
