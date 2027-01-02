#include <bits/stdc++.h>
using namespace std;
int main(){long long T;if(scanf("%lld",&T)!=1)return 0;
 long long L,X,Y;scanf("%lld %lld %lld",&L,&X,&Y);
 int Q;scanf("%d",&Q);
 const double PI=acos(-1.0);
 for(int q=0;q<Q;q++){long long E;scanf("%lld",&E);
   double th=2.0*PI*(double)(E%T)/(double)T;
   double py=-((double)L/2.0)*sin(th);
   double pz=((double)L/2.0)-((double)L/2.0)*cos(th);
   double hz=hypot((double)X,(double)Y-py);
   double ang=atan2(pz,hz)*180.0/PI;
   printf("%.12f\n",ang);
 }
 return 0;}
