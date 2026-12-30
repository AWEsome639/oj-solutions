#include <cstdio>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;

int n;
vector<double> R, Z;

double f(double h){
    double best=0;
    for(int i=0;i<n;i++){
        double g = R[i]*h/(h-Z[i]);
        if(g>best) best=g;
    }
    return h*best*best;
}

int main(){
    if(scanf("%d",&n)!=1) return 0;
    R.resize(n); Z.resize(n);
    double zmax=0;
    for(int i=0;i<n;i++){
        double x,y,z; scanf("%lf %lf %lf",&x,&y,&z);
        R[i]=sqrt(x*x+y*y); Z[i]=z;
        if(z>zmax) zmax=z;
    }
    double lo=zmax*(1.0+1e-9), hi=3.0*zmax;
    double bf=f(hi), bh=hi;
    for(int it=0; it<400; it++){
        double m1=lo+(hi-lo)/3.0, m2=hi-(hi-lo)/3.0;
        if(f(m1)<f(m2)) hi=m2; else lo=m1;
    }
    double h=0.5*(lo+hi);
    bf=f(h); bh=h;
    for(int i=0;i<n;i++){
        double c=3.0*Z[i];
        if(c>zmax*(1.0+1e-9) && c<=3.0*zmax){
            double v=f(c);
            if(v<bf){ bf=v; bh=c; }
        }
    }
    double best=0;
    for(int i=0;i<n;i++){
        double g=R[i]*bh/(bh-Z[i]);
        if(g>best) best=g;
    }
    printf("%.3f %.3f\n", bh, best);
    return 0;
}
