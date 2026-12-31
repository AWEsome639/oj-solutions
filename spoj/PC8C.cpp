#include <bits/stdc++.h>
using namespace std;
struct Pt { double x, y; };
static double cross(const Pt&o,const Pt&a,const Pt&b){return (a.x-o.x)*(b.y-o.y)-(a.y-o.y)*(b.x-o.x);}
static double sgn(double v){return v>0?1:(v<0?-1:0);}
static bool onSeg(const Pt&a,const Pt&b,const Pt&p){
    return fabs(cross(a,b,p))<1e-9 && p.x>=min(a.x,b.x)-1e-9 && p.x<=max(a.x,b.x)+1e-9 && p.y>=min(a.y,b.y)-1e-9 && p.y<=max(a.y,b.y)+1e-9;
}
static bool segInt(const Pt&a,const Pt&b,const Pt&c,const Pt&d){
    double d1=sgn(cross(c,d,a)), d2=sgn(cross(c,d,b)), d3=sgn(cross(a,b,c)), d4=sgn(cross(a,b,d));
    if(d1==0&&onSeg(c,d,a)) return true;
    if(d2==0&&onSeg(c,d,b)) return true;
    if(d3==0&&onSeg(a,b,c)) return true;
    if(d4==0&&onSeg(a,b,d)) return true;
    return d1*d2<0 && d3*d4<0;
}
static double dist2(const Pt&a,const Pt&b){double dx=a.x-b.x,dy=a.y-b.y;return sqrt(dx*dx+dy*dy);}
static double ptSeg(const Pt&p,const Pt&a,const Pt&b){
    double L2=(b.x-a.x)*(b.x-a.x)+(b.y-a.y)*(b.y-a.y);
    if(L2<=0) return dist2(p,a);
    double t=((p.x-a.x)*(b.x-a.x)+(p.y-a.y)*(b.y-a.y))/L2;
    if(t<0)t=0; if(t>1)t=1;
    Pt q; q.x=a.x+(b.x-a.x)*t; q.y=a.y+(b.y-a.y)*t;
    return dist2(p,q);
}
static double segSeg(const Pt&a,const Pt&b,const Pt&c,const Pt&d){
    if(segInt(a,b,c,d)) return 0.0;
    double v=min(min(ptSeg(a,c,d),ptSeg(b,c,d)),min(ptSeg(c,a,b),ptSeg(d,a,b)));
    return v;
}
static bool inPoly(const vector<Pt>&P,const Pt&p){
    int n=P.size(); bool in=false;
    for(int i=0,j=n-1;i<n;j=i++){
        if(onSeg(P[j],P[i],p)) return true;
        bool cond=((P[i].y>p.y)!=(P[j].y>p.y)) && (p.x < (P[j].x-P[i].x)*(p.y-P[i].y)/(P[j].y-P[i].y)+P[i].x);
        if(cond) in=!in;
    }
    return in;
}
static double polyDist(const vector<Pt>&A,const vector<Pt>&B){
    int na=A.size(), nb=B.size();
    for(int i=0;i<na;i++) if(inPoly(B,A[i])) return 0.0;
    for(int j=0;j<nb;j++) if(inPoly(A,B[j])) return 0.0;
    double best=1e18;
    for(int i=0;i<na;i++) for(int j=0;j<nb;j++){
        double v=segSeg(A[i],A[(i+1)%na],B[j],B[(j+1)%nb]);
        if(v<best) best=v;
    }
    return best;
}
static bool blockedAt(double r, const vector<double>& tg, const vector<double>& bg, const vector<vector<double> >& D){
    int n=tg.size(); if(n==0) return false;
    vector<int> par(n); for(int i=0;i<n;i++) par[i]=i;
    function<int(int)> find=[&](int v){ while(par[v]!=v){ par[v]=par[par[v]]; v=par[v]; } return v; };
    for(int i=0;i<n;i++) for(int j=i+1;j<n;j++) if(D[i][j]<=2.0*r){ int a=find(i), b=find(j); if(a!=b) par[a]=b; }
    set<int> tops, bots;
    for(int i=0;i<n;i++){ if(tg[i]<=2.0*r) tops.insert(find(i)); if(bg[i]<=2.0*r) bots.insert(find(i)); }
    for(int t: tops) if(bots.count(t)) return true;
    return false;
}
int main(){
    int w,N;
    while(scanf("%d %d",&w,&N)==2){
        if(w==0&&N==0) break;
        vector<vector<Pt> > obs(N);
        double hw=w/2.0;
        vector<double> topGap(N), botGap(N);
        for(int i=0;i<N;i++){
            int ni; scanf("%d",&ni);
            obs[i].resize(ni);
            double mn=1e18,mx=-1e18;
            for(int j=0;j<ni;j++){ scanf("%lf %lf",&obs[i][j].x,&obs[i][j].y); mn=min(mn,obs[i][j].y); mx=max(mx,obs[i][j].y); }
            topGap[i]=hw-mx; botGap[i]=mn+hw;
        }
        double d0=1e18;
        { Pt o; o.x=0; o.y=0;
          for(int i=0;i<N;i++){ int ni=obs[i].size(); double best=1e18;
            for(int j=0;j<ni;j++){ double v=ptSeg(o,obs[i][j],obs[i][(j+1)%ni]); if(v<best) best=v; }
            if(best<d0) d0=best; } }
        if(N==0) d0=1e18;
        vector<vector<double> > D(N, vector<double>(N,0.0));
        for(int i=0;i<N;i++) for(int j=i+1;j<N;j++){
            double d=polyDist(obs[i],obs[j]);
            D[i][j]=D[j][i]=d;
        }
        double hi=min(hw, d0);
        bool bl=blockedAt(1e-9, topGap, botGap, D);
        if(bl){ printf("impossible\n"); continue; }
        if(!blockedAt(hi, topGap, botGap, D)){ printf("%.2f\n",hi); continue; }
        double lo2=0.0, hi2=hi;
        for(int it=0; it<80; it++){
            double mid=(lo2+hi2)/2;
            if(blockedAt(mid, topGap, botGap, D)) hi2=mid; else lo2=mid;
        }
        printf("%.2f\n",hi2);
    }
    return 0;
}
