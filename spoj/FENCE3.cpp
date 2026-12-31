#include <bits/stdc++.h>
using namespace std;

static int F;
static double ax[160], ay[160], bx[160], by[160];

static inline double segdist(double px, double py, int k){
    double dx, dy;
    if(ax[k] == bx[k]){
        dx = fabs(px - ax[k]);
        double lo = min(ay[k], by[k]), hi = max(ay[k], by[k]);
        if(py < lo) dy = lo - py; else if(py > hi) dy = py - hi; else dy = 0.0;
    } else {
        dy = fabs(py - ay[k]);
        double lo = min(ax[k], bx[k]), hi = max(ax[k], bx[k]);
        if(px < lo) dx = lo - px; else if(px > hi) dx = px - hi; else dx = 0.0;
    }
    return sqrt(dx*dx + dy*dy);
}

static double cost(double px, double py){
    double s = 0.0;
    for(int k=0;k<F;k++) s += segdist(px, py, k);
    return s;
}

// inner: minimize over y in [0,100] for fixed x
static double bestY(double x, double &outy){
    double lo = 0.0, hi = 100.0;
    for(int it=0; it<130; it++){
        double m1 = lo + (hi-lo)/3.0, m2 = hi - (hi-lo)/3.0;
        double c1 = cost(x, m1), c2 = cost(x, m2);
        if(c1 <= c2) hi = m2; else lo = m1;
    }
    double y = (lo+hi)/2.0;
    outy = y;
    return cost(x, y);
}

int main(){
    if(scanf("%d",&F) != 1) return 0;
    for(int k=0;k<F;k++){
        double x1,y1,x2,y2;
        scanf("%lf %lf %lf %lf",&x1,&y1,&x2,&y2);
        ax[k]=x1; ay[k]=y1; bx[k]=x2; by[k]=y2;
    }
    double lo = 0.0, hi = 100.0, y0=0.0;
    for(int it=0; it<130; it++){
        double m1 = lo + (hi-lo)/3.0, m2 = hi - (hi-lo)/3.0;
        double y1,y2;
        double c1 = bestY(m1, y1);
        double c2 = bestY(m2, y2);
        if(c1 <= c2) hi = m2; else lo = m1;
    }
    double x = (lo+hi)/2.0, y;
    double val = bestY(x, y);
    printf("%.1f %.1f %.1f\n", x, y, val);
    return 0;
}
