#include <cstdio>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;
int n;
vector<double> wx;                 // 每堵墙的 x
vector<vector<pair<double,double>>> gap;  // 每堵墙的空缺 (a,b)
struct P{ double x,y; };
vector<P> pts;
// 检查从 u 到 v 的线段是否不穿过任何墙（在每堵介于 x 范围内的墙上，交点必须在某个缺口内）
bool ok(const P&A,const P&B){
    for(int wi=0;wi<n;wi++){
        double x=wx[wi];
        if(x<=min(A.x,B.x)+1e-9 || x>=max(A.x,B.x)-1e-9) continue;
        // 线段参数
        double t=(x-A.x)/(B.x-A.x);
        double y=A.y+t*(B.y-A.y);
        bool inside=false;
        for(auto&g:gap[wi]) if(y>g.first-1e-9 && y<g.second+1e-9){ inside=true; break; }
        if(!inside) return false;
    }
    return true;
}
int main(){
    if(scanf("%d",&n)!=1)return 0;
    wx.assign(n,0);
    gap.assign(n, {});
    for(int i=0;i<n;i++){
        double x,a1,b1,a2,b2;
        if(scanf("%lf %lf %lf %lf %lf",&x,&a1,&b1,&a2,&b2)!=5) return 0;
        wx[i]=x;
        gap[i].push_back({a1,b1});
        gap[i].push_back({a2,b2});
    }
    pts.push_back({0,5});
    pts.push_back({10,5});
    for(int i=0;i<n;i++){
        for(auto&g:gap[i]){
            pts.push_back({wx[i], g.first});
            pts.push_back({wx[i], g.second});
        }
    }
    int N=pts.size();
    const double INF=1e18;
    vector<double> d(N, INF);
    vector<char> vis(N,0);
    d[0]=0;
    for(int it=0;it<N;it++){
        int u=-1;
        for(int i=0;i<N;i++) if(!vis[i]&&(u<0||d[i]<d[u])) u=i;
        if(u<0||d[u]>=INF) break;
        vis[u]=1;
        for(int v=0;v<N;v++) if(!vis[v]){
            if(!ok(pts[u],pts[v])) continue;
            double dist=hypot(pts[u].x-pts[v].x, pts[u].y-pts[v].y);
            if(d[u]+dist<d[v]) d[v]=d[u]+dist;
        }
    }
    printf("%.2f\n", d[1]);
    return 0;
}
