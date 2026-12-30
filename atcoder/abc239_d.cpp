#include <cstdio>
static bool isp(int x){if(x<2)return false;for(int d=2;(long long)d*d<=x;d++)if(x%d==0)return false;return true;}
int main(){int A,B,C,D;if(scanf("%d %d %d %d",&A,&B,&C,&D)!=4)return 0;
 for(int a=A;a<=B;a++){bool all=true;for(int c=C;c<=D;c++){if(isp(a+c)){all=false;break;}}
  if(all){printf("Takahashi\n");return 0;}}
 printf("Aoki\n");return 0;}
