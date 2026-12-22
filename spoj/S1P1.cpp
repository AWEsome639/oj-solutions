#include <cstdio>
#include <cmath>
int main(){double x1,y1,x2,y2;while(scanf("%lf %lf %lf %lf",&x1,&y1,&x2,&y2)==4){double dx=x1-x2,dy=y1-y2;printf("%g\n",sqrt(dx*dx+dy*dy));}return 0;}
