#include <bits/stdc++.h>
using namespace std;
int main(){double x;if(!(cin>>x))return 0;double lo=0,hi=200;for(int it=0;it<300;it++){double m1=lo+(hi-lo)/3,m2=hi-(hi-lo)/3;double f1=m1+x*pow(2.0,-m1/1.5),f2=m2+x*pow(2.0,-m2/1.5);if(f1<f2)hi=m2;else lo=m1;}double ans=lo+x*pow(2.0,-lo/1.5);printf("%.10f\n",ans);}
