#include <cstdio>
#include <cmath>
#include <algorithm>
int main(){double px,py;if(scanf("%lf %lf",&px,&py)!=2)return 0;int N;scanf("%d",&N);
double xs[12],ys[12];for(int i=0;i<N;i++)scanf("%lf %lf",&xs[i],&ys[i]);
double ans=1e18;
for(int i=0;i<N;i++){int j=(i+1)%N;double ax=xs[i],ay=ys[i],bx=xs[j],by=ys[j];
 double dx=bx-ax,dy=by-ay;double t=((px-ax)*dx+(py-ay)*dy)/(dx*dx+dy*dy);
 if(t<0)t=0;if(t>1)t=1;double qx=ax+t*dx,qy=ay+t*dy;
 double dd=sqrt((px-qx)*(px-qx)+(py-qy)*(py-qy));if(dd<ans)ans=dd;}
printf("%.10f\n",ans);return 0;}