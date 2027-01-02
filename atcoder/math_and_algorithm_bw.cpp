#include <bits/stdc++.h>
int main(){
 double bestR=-1; std::vector<std::pair<double,double>> best;
 for(double d=0.20;d>0.10;d-=0.001){
   double h=d*sqrt(3.0)/2.0;
   std::vector<std::pair<double,std::pair<double,double>>> pts;
   for(int j=-30;j<=30;j++)for(int i=-30;i<=30;i++){
     double x=((double)i+0.5*((j&1)?1.0:0.0))*d, y=(double)j*h;
     double r=sqrt(x*x+y*y);
     if(r<=0.96)pts.push_back({r,{x,y}});
   }
   if(pts.size()<100)continue;
   std::sort(pts.begin(),pts.end());
   double maxr=pts[99].first;
   double R=std::min(d/2.0,1.0-maxr);
   if(R>bestR){bestR=R;best.clear();for(int i=0;i<100;i++)best.push_back(pts[i].second);}
 }
 for(auto&p:best)printf("%.12f %.12f\n",p.first,p.second);
 return 0;}
