#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <algorithm>
#include <queue>
#include <utility>
using namespace std;
static const double PI = acos(-1.0);

int n;
vector<double> CX, CY, CR;            // objects: 0=S, 1=T, 2..n+1 = circles
vector<vector<pair<double,int> > > pts; // per real circle: (angle, node)
vector<vector<pair<int,double> > > adj;
vector<double> dist_;
vector<char> done_;

static inline int newNode(){ adj.push_back(vector<pair<int,double> >()); dist_.push_back(1e100); done_.push_back(0); return (int)adj.size()-1; }
static inline void addEdge(int a,int b,double w){ if(a==b) return; adj[a].push_back(make_pair(b,w)); adj[b].push_back(make_pair(a,w)); }
static inline void addCP(int i,double ang,int node){ pts[i].push_back(make_pair(ang,node)); }

// squared distance from point to segment
static inline double segDist2(double px,double py,double ax,double ay,double bx,double by){
    double vx=bx-ax, vy=by-ay;
    double wx=px-ax, wy=py-ay;
    double L=vx*vx+vy*vy;
    double t = (L>0)? (wx*vx+wy*vy)/L : 0.0;
    if(t<0)t=0; if(t>1)t=1;
    double dx=wx-t*vx, dy=wy-t*vy;
    return dx*dx+dy*dy;
}

// does segment a-b pass through interior of any circle except indices i,j (real indices)?
static bool blocked(double ax,double ay,double bx,double by,int i,int j){
    double minx=min(ax,bx), maxx=max(ax,bx), miny=min(ay,by), maxy=max(ay,by);
    for(int k=0;k<n;k++){
        if(k==i||k==j) continue;
        double cx=CX[k+2], cy=CY[k+2], r=CR[k+2];
        if(cx+r < minx-1e-9 || cx-r > maxx+1e-9) continue;
        if(cy+r < miny-1e-9 || cy-r > maxy+1e-9) continue;
        double d2=segDist2(cx,cy,ax,ay,bx,by);
        double lim=r*r - 1e-9*(1.0+r*r);
        if(d2 < lim) return true;
    }
    return false;
}

static void tangent(int oi,int oj){
    // oi,oj object ids, oi<oj, at least one is a real circle (id>=2)
    double x1=CX[oi], y1=CY[oi], r1=CR[oi];
    double x2=CX[oj], y2=CY[oj], r2=CR[oj];
    double dx=x2-x1, dy=y2-y1;
    double d=hypot(dx,dy);
    if(d<1e-12) return;
    double ux=dx/d, uy=dy/d;
    bool pt1=(oi<2), pt2=(oj<2);
    if(pt1 && pt2){
        if(!blocked(x1,y1,x2,y2,-1,-1)) addEdge(oi,oj,d);
        return;
    }
    int s2start = 1, s2end = 1;
    if(!pt1 && !pt2){ s2start=-1; s2end=1; }
    for(int s2=s2start;s2<=s2end;s2+=2){
        double delta = s2*r2 - r1;
        if(fabs(delta) > d + 1e-12) continue;
        double c = delta/d;
        if(c>1)c=1; if(c<-1)c=-1;
        double h2 = 1.0 - c*c; if(h2<0)h2=0;
        double h = sqrt(h2);
        for(int hs=0;hs<2;hs++){
            if(hs==1 && h<=1e-15) break;
            double sg = hs? -1.0 : 1.0;
            double nx = ux*c - uy*h*sg;
            double ny = uy*c + ux*h*sg;
            double p1x = x1 - r1*nx,          p1y = y1 - r1*ny;
            double p2x = x2 - s2*r2*nx,       p2y = y2 - s2*r2*ny;
            int ri = pt1? -1 : oi-2;
            int rj = pt2? -1 : oj-2;
            if(blocked(p1x,p1y,p2x,p2y,ri,rj)) continue;
            int na = pt1? oi : newNode();
            int nb = pt2? oj : newNode();
            double w=hypot(p2x-p1x,p2y-p1y);
            if(!pt1){ double a=atan2(p1y-y1,p1x-x1); if(a<0)a+=2*PI; addCP(ri,a,na); }
            if(!pt2){ double a=atan2(p2y-y2,p2x-x2); if(a<0)a+=2*PI; addCP(rj,a,nb); }
            addEdge(na,nb,w);
        }
    }
}

int main(){
    double sx,sy,tx,ty;
    if(scanf("%lf %lf %lf %lf",&sx,&sy,&tx,&ty)!=4) return 0;
    if(scanf("%d",&n)!=1) return 0;
    CX.assign(n+2,0); CY.assign(n+2,0); CR.assign(n+2,0);
    CX[0]=sx; CY[0]=sy; CR[0]=0;
    CX[1]=tx; CY[1]=ty; CR[1]=0;
    for(int k=0;k<n;k++){
        scanf("%lf %lf %lf",&CX[k+2],&CY[k+2],&CR[k+2]);
    }
    pts.assign(n, vector<pair<double,int> >());
    newNode(); newNode(); // 0=S,1=T

    vector<pair<int,int> > prs;
    int N=n+2;
    for(int a=0;a<N;a++) for(int b=a+1;b<N;b++) tangent(a,b);

    for(int i=0;i<n;i++){
        if(pts[i].empty()) continue;
        sort(pts[i].begin(),pts[i].end());
        int K=(int)pts[i].size();
        if(K<2) continue;
        double r=CR[i+2];
        for(int k=0;k<K;k++){
            int nx=(k+1)%K;
            double gap = pts[i][nx].first - pts[i][k].first;
            if(gap<0) gap += 2*PI;
            addEdge(pts[i][k].second, pts[i][nx].second, r*gap);
        }
    }

    priority_queue<pair<double,int>, vector<pair<double,int> >, greater<pair<double,int> > > pq;
    dist_[0]=0; pq.push(make_pair(0.0,0));
    while(!pq.empty()){
        pair<double,int> top=pq.top(); pq.pop();
        int u=top.second; double du=top.first;
        if(du > dist_[u]+1e-12) continue;
        if(u==1) break;
        for(size_t e=0;e<adj[u].size();e++){
            int v=adj[u][e].first; double w=adj[u][e].second;
            if(du + w < dist_[v]){
                dist_[v]=du+w;
                pq.push(make_pair(dist_[v],v));
            }
        }
    }
    if(!(dist_[1] < 1e90)) abort();
    double ans=dist_[1];
#ifdef DEBUG_RAW
    fprintf(stderr,"%.9f\n", ans);
#endif
    printf("%.1f\n", ans+1e-9);
    return 0;
}
