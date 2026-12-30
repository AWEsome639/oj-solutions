#include <cstdio>
#include <cmath>
struct P{double x,y;};
static double dist(P a,P b){ double dx=a.x-b.x, dy=a.y-b.y; return sqrt(dx*dx+dy*dy); }
static P circle2(P a,P b){ P c; c.x=(a.x+b.x)/2; c.y=(a.y+b.y)/2; return c; }
static P circle3(P a,P b,P c){
    double ax=a.x,ay=a.y,bx=b.x,by=b.y,cx=c.x,cy=c.y;
    double d=2*(ax*(by-cy)+bx*(cy-ay)+cx*(ay-by));
    if(fabs(d)<1e-12) return circle2(a,b);
    double ux=((ax*ax+ay*ay)*(by-cy)+(bx*bx+by*by)*(cy-ay)+(cx*cx+cy*cy)*(ay-by))/d;
    double uy=((ax*ax+ay*ay)*(cx-bx)+(bx*bx+by*by)*(ax-cx)+(cx*cx+cy*cy)*(bx-ax))/d;
    P r; r.x=ux; r.y=uy; return r;
}
static bool inside(P p,P c,double r){ return dist(p,c)<=r+1e-9; }
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    P p[305];
    for(int i=0;i<n;i++) scanf("%lf %lf",&p[i].x,&p[i].y);
    P c=p[0]; double r=0;
    for(int i=0;i<n;i++){
        if(inside(p[i],c,r)) continue;
        c=p[i]; r=0;
        for(int j=0;j<i;j++){
            if(inside(p[j],c,r)) continue;
            c=circle2(p[i],p[j]); r=dist(p[i],c);
            for(int k=0;k<j;k++){
                if(inside(p[k],c,r)) continue;
                c=circle3(p[i],p[j],p[k]); r=dist(p[i],c);
            }
        }
    }
    printf("%.2f\n", 2*r);
    return 0;
}
