#include <cstdio>
#include <cmath>
int main(){double ax,ay,bx,by,cx,cy;scanf("%lf %lf %lf %lf %lf %lf",&ax,&ay,&bx,&by,&cx,&cy);
double dx=cx-bx,dy=cy-by;double l2=dx*dx+dy*dy;double t=((ax-bx)*dx+(ay-by)*dy)/l2;if(t<0)t=0;if(t>1)t=1;
double px=bx+t*dx,py=by+t*dy;printf("%.10f\n",sqrt((ax-px)*(ax-px)+(ay-py)*(ay-py)));return 0;}
