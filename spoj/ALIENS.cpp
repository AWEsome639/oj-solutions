#include <bits/stdc++.h>
using namespace std;
struct Point{ double x,y; };
double dist2(const Point&a,const Point&b){ double dx=a.x-b.x,dy=a.y-b.y; return dx*dx+dy*dy; }
struct Circle{ Point c; double r; };
bool inside(const Circle& c, const Point& p){
    if(c.r < 0) return false;
    double d2=dist2(c.c,p), r2=c.r*c.r;
    return d2 <= r2 + 1e-9*max(1.0,r2);
}
Circle diameter(const Point&a,const Point&b){
    Point c{(a.x+b.x)/2,(a.y+b.y)/2};
    Circle res{c, sqrt(dist2(a,b))/2};
    return res;
}
Circle circumcircle(const Point&a,const Point&b,const Point&c){
    double ax=a.x, ay=a.y, bx=b.x, by=b.y, cx=c.x, cy=c.y;
    double d=2*(ax*(by-cy)+bx*(cy-ay)+cx*(ay-by));
    if(fabs(d)<1e-18){
        Circle r1=diameter(a,b), r2=diameter(a,c), r3=diameter(b,c);
        Circle best=r1;
        if(r2.r>best.r) best=r2;
        if(r3.r>best.r) best=r3;
        return best;
    }
    double ux=((ax*ax+ay*ay)*(by-cy)+(bx*bx+by*by)*(cy-ay)+(cx*cx+cy*cy)*(ay-by))/d;
    double uy=((ax*ax+ay*ay)*(cx-bx)+(bx*bx+by*by)*(ax-cx)+(cx*cx+cy*cy)*(bx-ax))/d;
    Circle res{{ux,uy},0};
    res.r=sqrt(dist2(res.c,a));
    return res;
}
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    mt19937 rng(712367821);
    while(T--){
        int n; scanf("%d",&n);
        vector<Point> p(n);
        for(int i=0;i<n;i++) scanf("%lf %lf",&p[i].x,&p[i].y);
        shuffle(p.begin(),p.end(),rng);
        Circle c{{0,0},-1};
        for(int i=0;i<n;i++){
            if(inside(c,p[i])) continue;
            c=Circle{p[i],0};
            for(int j=0;j<i;j++){
                if(inside(c,p[j])) continue;
                c=diameter(p[i],p[j]);
                for(int k=0;k<j;k++){
                    if(inside(c,p[k])) continue;
                    c=circumcircle(p[i],p[j],p[k]);
                }
            }
        }
        if(fabs(c.c.x)<0.0005) c.c.x=0;
        if(fabs(c.c.y)<0.0005) c.c.y=0;
        printf("%.2f\n%.2f %.2f\n", c.r, c.c.x, c.c.y);
    }
    return 0;
}
