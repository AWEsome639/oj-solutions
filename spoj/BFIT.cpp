#include <cstdio>
#include <cmath>
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int N; scanf("%d",&N);
        double sx=0,sy=0,sxx=0,sxy=0;
        for(int t=1;t<=N;t++){
            double y; scanf("%lf",&y);
            sx+=t; sy+=y; sxx+=(double)t*t; sxy+=(double)t*y;
        }
        double den=N*sxx-sx*sx;
        double a=0,b=0;
        if(fabs(den)<1e-12){ a=0; b=sy/N; }
        else { a=(N*sxy-sx*sy)/den; b=(sy-a*sx)/N; }
        if(fabs(a)<5e-5) a=0; if(fabs(b)<5e-5) b=0;
        printf("%.4f %.4f\n", a, b);
    }
    return 0;
}
