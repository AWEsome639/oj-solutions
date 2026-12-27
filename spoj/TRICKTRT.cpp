#include <bits/stdc++.h>
using namespace std;
int main(){
    int n;
    while(scanf("%d",&n)==1 && n){
        vector<double> xs(n), ys(n);
        double lo=1e300, hi=-1e300;
        for(int i=0;i<n;i++){
            scanf("%lf %lf",&xs[i],&ys[i]);
            lo=min(lo,xs[i]); hi=max(hi,xs[i]);
        }
        auto val=[&](double x)->double{
            double best=0;
            for(int i=0;i<n;i++){
                double dx=x-xs[i];
                double v=dx*dx+ys[i]*ys[i];
                if(v>best) best=v;
            }
            return best;
        };
        for(int it=0; it<150; it++){
            double m1=lo+(hi-lo)/3.0;
            double m2=hi-(hi-lo)/3.0;
            if(val(m1) < val(m2)) hi=m2;
            else lo=m1;
        }
        double x=(lo+hi)/2.0;
        double t=sqrt(val(x));
        printf("%.9f %.9f\n", x, t);
    }
    return 0;
}
