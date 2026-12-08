#include <cstdio>
#include <cmath>
#include <vector>
#include <algorithm>
using namespace std;
struct P{ double x,y; };
double dist(P a,P b){ return hypot(a.x-b.x,a.y-b.y); }
double cross3(P a,P b,P c){ return (b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x); }
bool segIntersect(P a,P b,P c,P d,double&t,bool&within){
    // 线段 ab 与 cd 的交点参数 t（在 ab 上）
    double d1=cross3(a,b,c), d2=cross3(a,b,d);
    double d3=cross3(c,d,a), d4=cross3(c,d,b);
    if(((d1>0&&d2<0)||(d1<0&&d2>0)) && ((d3>0&&d4<0)||(d3<0&&d4>0))){
        t=d1/(d1-d2);
        within=true;
        return true;
    }
    // 处理共线/端点等退化：视为不合法（保守）
    within=false;
    return false;
}
struct Pyr{
    P c[4];     // 四个底角（按顺序）
    double h;   // 高
    P center;
};
P unfoldApex(const Pyr&p,int e){
    P A=p.c[e], B=p.c[(e+1)%4];
    P mid{ (A.x+B.x)/2, (A.y+B.y)/2 };
    double L=dist(A,B);
    // 边的方向与外法向（背离中心）
    double dx=B.x-A.x, dy=B.y-A.y;
    double len=hypot(dx,dy);
    P nrm{ -dy/len, dx/len };
    // 判断哪一侧是外侧
    P test{ mid.x+nrm.x, mid.y+nrm.y };
    if(dist(test,p.center) < dist(mid,p.center)) { nrm.x=-nrm.x; nrm.y=-nrm.y; }
    double slant=sqrt(p.h*p.h + (L/2)*(L/2));
    return P{ mid.x+nrm.x*slant, mid.y+nrm.y*slant };
}
int main(){
    Pyr p1,p2;
    double x1,y1,x2,y2;
    if(scanf("%lf %lf %lf %lf %lf",&x1,&y1,&x2,&y2,&p1.h)!=5)return 0;
    {
        double dx=x2-x1, dy=y2-y1;
        P A{x1,y1}, B{x2,y2};
        P n{-dy, dx};   // 逆时针 90°，指向向量左侧
        p1.c[0]=A; p1.c[1]=B;
        p1.c[2]=P{B.x+n.x, B.y+n.y};
        p1.c[3]=P{A.x+n.x, A.y+n.y};
        p1.center=P{ (p1.c[0].x+p1.c[2].x)/2, (p1.c[0].y+p1.c[2].y)/2 };
    }
    double x3,y3,x4,y4;
    if(scanf("%lf %lf %lf %lf %lf",&x3,&y3,&x4,&y4,&p2.h)!=5)return 0;
    {
        double dx=x4-x3, dy=y4-y3;
        P A{x3,y3}, B{x4,y4};
        P n{-dy, dx};
        p2.c[0]=A; p2.c[1]=B;
        p2.c[2]=P{B.x+n.x, B.y+n.y};
        p2.c[3]=P{A.x+n.x, A.y+n.y};
        p2.center=P{ (p2.c[0].x+p2.c[2].x)/2, (p2.c[0].y+p2.c[2].y)/2 };
    }
    double best=1e18;
    for(int e1=0;e1<4;e1++)for(int e2=0;e2<4;e2++){
        P u1=unfoldApex(p1,e1), u2=unfoldApex(p2,e2);
        P A1=p1.c[e1], B1=p1.c[(e1+1)%4];
        P A2=p2.c[e2], B2=p2.c[(e2+1)%4];
        double t1,t2; bool w1,w2;
        bool ok1=segIntersect(u1,u2,A1,B1,t1,w1);
        bool ok2=segIntersect(u1,u2,A2,B2,t2,w2);
        if(!ok1||!ok2) continue;
        if(t1<0||t1>1||t2<0||t2>1) continue;
        double d=dist(u1,u2);
        if(d<best) best=d;
    }
    if(best>1e17){ // 兜底：取所有组合的最小值
        for(int e1=0;e1<4;e1++)for(int e2=0;e2<4;e2++){
            double d=dist(unfoldApex(p1,e1), unfoldApex(p2,e2));
            if(d<best) best=d;
        }
    }
    printf("%.9f\n", best);
    return 0;
}
