#include <cstdio>
#include <cmath>
int main(){double a,b,x;scanf("%lf%lf%lf",&a,&b,&x);double v=a*a*b;double t;if(x*2.0<=v)t=a*b*b/(2.0*x);else t=2.0*(v-x)/(a*a*a);printf("%.10f\n",atan(t)*180.0/M_PI);return 0;}
