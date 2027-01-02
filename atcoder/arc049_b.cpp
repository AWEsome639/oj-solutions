#include <bits/stdc++.h>
using namespace std;
int main(){ int N; if(!(cin>>N)) return 0;
  vector<long double> x(N),y(N),c(N);
  for(int i=0;i<N;i++){ long double a,b,cc; cin>>a>>b>>cc; x[i]=a;y[i]=b;c[i]=cc; }
  auto ok=[&](long double T)->bool{
    long double lx=-2e30L, rx=2e30L, ly=-2e30L, ry=2e30L;
    for(int i=0;i<N;i++){
      long double t=T/c[i];
      lx=max(lx, x[i]-t); rx=min(rx, x[i]+t);
      ly=max(ly, y[i]-t); ry=min(ry, y[i]+t);
    }
    return lx<=rx && ly<=ry;
  };
  long double lo=0.0L, hi=4e8L;
  for(int it=0;it<200;it++){ long double mid=(lo+hi)/2; if(ok(mid)) hi=mid; else lo=mid; }
  printf("%.15Lf\n", hi);
  return 0; }
