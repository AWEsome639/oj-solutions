#include <cstdio>
int main(){double L,X,Y,S,D;if(scanf("%lf %lf %lf %lf %lf",&L,&X,&Y,&S,&D)!=5)return 0;
double dist=D-S;while(dist<0)dist+=L;while(dist>=L)dist-=L;
double best=1e30;
if(dist==0)best=0;else{best=dist/(X+Y);}
double back=L-dist;if(back==0)best=0;else if(Y>X){double t2=back/(Y-X);if(t2<best)best=t2;}
printf("%.10f\n",best);return 0;}
