#include <cstdio>
#include <cmath>
int main(){int n;if(scanf("%d",&n)!=1)return 0;
double x0,y0,xh,yh;
scanf("%lf %lf %lf %lf",&x0,&y0,&xh,&yh);
double cx=(x0+xh)/2, cy=(y0+yh)/2;
double dx=x0-cx, dy=y0-cy;
double th=2*M_PI/n;
double nx=cx+dx*cos(th)-dy*sin(th);
double ny=cy+dx*sin(th)+dy*cos(th);
printf("%.11f %.11f\n",nx,ny);
return 0;}
