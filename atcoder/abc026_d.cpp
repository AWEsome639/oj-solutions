#include <bits/stdc++.h>
using namespace std;
int main(){ long double A,B,C; if(!(cin>>A)) return 0; cin>>B>>C;
  long double PI=acosl(-1.0L);
  auto f=[&](long double t)->long double{
    long double u=C*t;
    long double k=floorl(u), r=u-k;
    long long kk=(long long)fmodl(k,2.0L);
    long double sn=(kk==0? sinl(PI*r) : -sinl(PI*r));
    return A*t + B*sn;
  };
  long double lo=0.0L, hi=200.0L;
  for(int it=0;it<200;it++){
    long double mid=(lo+hi)/2;
    if(f(mid)>=100.0L) hi=mid; else lo=mid;
  }
  printf("%.15Lf\n", hi);
  return 0; }
