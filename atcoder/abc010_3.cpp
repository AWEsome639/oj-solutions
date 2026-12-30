#include <cstdio>
#include <cmath>
int main(){int txa,tya,txb,tyb,T,V,n;
 if(scanf("%d %d %d %d %d %d",&txa,&tya,&txb,&tyb,&T,&V)!=6) return 0;
 scanf("%d",&n);
 double lim=(double)T*V;
 for(int i=0;i<n;i++){int x,y;scanf("%d %d",&x,&y);
  double d1=hypot((double)x-txa,(double)y-tya);
  double d2=hypot((double)txb-x,(double)tyb-y);
  if(d1+d2<=lim+1e-9){printf("YES\n");return 0;}}
 printf("NO\n");}
