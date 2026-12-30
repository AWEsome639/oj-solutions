#include <cstdio>
#include <cmath>
int main(){
  int T; if(scanf("%d",&T)!=1) return 0;
  while(T--){
    double a,b,c,h,s1,s2; scanf("%lf %lf %lf %lf %lf %lf",&a,&b,&c,&h,&s1,&s2);
    double lo=-1000, hi=1000;
    for(int it=0; it<200; it++){
      double m1=lo+(hi-lo)/3, m2=hi-(hi-lo)/3;
      double f1=s1*sqrt((c-m1)*(c-m1)+(a+b)*(a+b)) + s2*sqrt(m1*m1+h*h);
      double f2=s1*sqrt((c-m2)*(c-m2)+(a+b)*(a+b)) + s2*sqrt(m2*m2+h*h);
      if(f1<f2) hi=m2; else lo=m1;
    }
    double t=(lo+hi)/2;
    double ans=s1*sqrt((c-t)*(c-t)+(a+b)*(a+b)) + s2*sqrt(t*t+h*h);
    printf("%.2f\n", ans);
  }
  return 0;
}
