#include <cstdio>
#include <cmath>
int main(){double xa,ya,xb,yb,xc,yc;
 if(scanf("%lf %lf %lf %lf %lf %lf",&xa,&ya,&xb,&yb,&xc,&yc)!=6) return 0;
 double s=fabs((xb-xa)*(yc-ya)-(xc-xa)*(yb-ya))/2.0;
 printf("%.5f\n",s);}
