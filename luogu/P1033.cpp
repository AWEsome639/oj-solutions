#include <cstdio>
#include <cmath>
int main(){double H,S1,V,L,K;int n;
if(scanf("%lf %lf %lf %lf %lf %d",&H,&S1,&V,&L,&K,&n)!=6)return 0;
double g=10.0;double h=H-K;if(h<0)h=0;
double t=sqrt(2.0*h/g);
double right=S1-V*t+L+0.0001;
double left=S1-V*t-0.0001;
int cnt=0;for(int i=0;i<n;i++){double x=i;if(x>=left&&x<=right)cnt++;}
printf("%d\n",cnt);return 0;}
