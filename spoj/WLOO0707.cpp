#include <cstdio>
#include <cmath>
#include <algorithm>
using namespace std;
int n; double px[35], py[35];
double f(double th){
  double c=cos(th), s=sin(th);
  double mn1=1e18,mx1=-1e18,mn2=1e18,mx2=-1e18;
  for(int i=0;i<n;i++){
    double u=px[i]*c+py[i]*s, v=-px[i]*s+py[i]*c;
    if(u<mn1)mn1=u; if(u>mx1)mx1=u;
    if(v<mn2)mn2=v; if(v>mx2)mx2=v;
  }
  return max(mx1-mn1, mx2-mn2);
}
int main(){
  int T; if(scanf("%d",&T)!=1) return 0;
  while(T--){
    scanf("%d",&n);
    for(int i=0;i<n;i++) scanf("%lf %lf",&px[i],&py[i]);
    if(n==1){ printf("0.00\n"); continue; }
    const int M=4000; const double PI=acos(-1.0);
    double step=(PI/2)/M, best=1e18, bth=0;
    for(int i=0;i<M;i++){ double th=i*step, v=f(th); if(v<best){best=v;bth=th;} }
    double lo=bth-2*step, hi=bth+2*step;
    for(int it=0;it<200;it++){
      double m1=lo+(hi-lo)/3, m2=hi-(hi-lo)/3;
      double v1=f(m1), v2=f(m2);
      if(v1<v2) hi=m2; else lo=m1;
      best=min(best,min(v1,v2));
    }
    double ans=best*best;
    if(ans<0) ans=0;
    printf("%.2f\n", ans);
  }
  return 0;
}
