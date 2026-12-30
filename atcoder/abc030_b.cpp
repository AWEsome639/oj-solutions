#include <cstdio>
#include <cmath>
int main(){int n,m;scanf("%d%d",&n,&m);double h=(n%12)*30.0+m*0.5;double mi=m*6.0;double d=fabs(h-mi);if(d>180.0)d=360.0-d;printf("%.10f\n",d);return 0;}
