#include <bits/stdc++.h>
using namespace std;
struct P { double x, y; };
static double cross(const P&o,const P&a,const P&b){return (a.x-o.x)*(b.y-o.y)-(a.y-o.y)*(b.x-o.x);}
static double dot(const P&o,const P&a,const P&b){return (a.x-o.x)*(b.x-o.x)+(a.y-o.y)*(b.y-o.y);}
static double dist(const P&a,const P&b){double dx=a.x-b.x,dy=a.y-b.y;return sqrt(dx*dx+dy*dy);}
static double ptSeg(const P&p,const P&a,const P&b){
    double L2=(b.x-a.x)*(b.x-a.x)+(b.y-a.y)*(b.y-a.y);
    if(L2<=0) return dist(p,a);
    double t=dot(a,p,b)/L2;
    if(t<0)t=0; if(t>1)t=1;
    P q; q.x=a.x+(b.x-a.x)*t; q.y=a.y+(b.y-a.y)*t;
    return dist(p,q);
}
static int nxt(int i,int n){return (i+1)%n;}
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int ni; if(scanf("%d",&ni)!=1) return 0;
        vector<P> ip(ni);
        for(int i=0;i<ni;i++) scanf("%lf %lf",&ip[i].x,&ip[i].y);
        int no; scanf("%d",&no);
        vector<P> op(no);
        for(int i=0;i<no;i++) scanf("%lf %lf",&op[i].x,&op[i].y);
        double best=1e18;
        for(int i=0;i<ni;i++){
            P a=ip[i], b=ip[nxt(i,ni)];
            for(int j=0;j<no;j++){
                P c=op[j], d=op[nxt(j,no)];
                double v=min(min(ptSeg(a,c,d),ptSeg(b,c,d)),min(ptSeg(c,a,b),ptSeg(d,a,b)));
                if(v<best) best=v;
            }
        }
        if(best<0) best=0;
        printf("%.6f\n",best);
    }
    return 0;
}
