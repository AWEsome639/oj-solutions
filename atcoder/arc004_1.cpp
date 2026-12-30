#include <cstdio>
#include <cmath>
int main(){int n;if(scanf("%d",&n)!=1)return 0;double x[105],y[105];
 for(int i=0;i<n;i++)scanf("%lf %lf",&x[i],&y[i]);
 double best=0;for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){double d=hypot(x[i]-x[j],y[i]-y[j]);if(d>best)best=d;}
 printf("%.10f\n",best);return 0;}
