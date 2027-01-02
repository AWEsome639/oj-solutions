#include <bits/stdc++.h>
using namespace std;
int main(){int N;scanf("%d",&N);vector<long long> X(N),Y(N);
 for(int i=0;i<N;i++)scanf("%lld %lld",&X[i],&Y[i]);
 const double PI=acos(-1.0);
 double best=0;
 vector<double> ang(N-1);
 for(int j=0;j<N;j++){
   int m=0;
   for(int t=0;t<N;t++){ if(t==j)continue; double a=atan2((double)(Y[t]-Y[j]),(double)(X[t]-X[j])); if(a<0)a+=2*PI; ang[m++]=a; }
   sort(ang.begin(),ang.begin()+m);
   for(int i=0;i<m;i++){
     double base=ang[i];
     int lo=i,hi=i+m; // find last index k in [i, i+m) with ang[k%m]+(k>=m?2PI:0)-base <= PI
     int l=i,r=i+m-1,res=i;
     while(l<=r){int mid=(l+r)/2;double v=ang[mid%m]+(mid>=m?2*PI:0);if(v-base<=PI+1e-12){res=mid;l=mid+1;}else r=mid-1;}
     double d=ang[res%m]+(res>=m?2*PI:0)-base;
     if(d>PI)d=PI;
     best=max(best,d);
   }
 }
 printf("%.12f\n",best*180.0/PI);return 0;}
