#include <cstdio>
#include <cmath>
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        double R,H; if(scanf("%lf %lf",&R,&H)!=2) return 0;
        double L=sqrt(R*R+H*H);
        double a=R*H/3.0, b=L;
        double f1=a*1.0+b*1.0-2*L;
        double u;
        if(f1<=0.0) u=1.0;
        else {
            double lo=0.0, hi=1.0;
            for(int it=0;it<200;it++){
                double mid=(lo+hi)/2.0;
                double f=a*mid*mid*mid+b*mid*mid-2*L;
                if(f<0) lo=mid; else hi=mid;
            }
            u=(lo+hi)/2.0;
        }
        printf("%.6f\n",u*H);
    }
    return 0;
}
