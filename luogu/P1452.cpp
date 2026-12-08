#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
struct P{ ll x,y; };
ll cross(const P&o,const P&a,const P&b){
    return (a.x-o.x)*(b.y-o.y) - (a.y-o.y)*(b.x-o.x);
}
ll dist2(const P&a,const P&b){ ll dx=a.x-b.x, dy=a.y-b.y; return dx*dx+dy*dy; }
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    vector<P> pts(n);
    for(int i=0;i<n;i++){ if(scanf("%lld %lld",&pts[i].x,&pts[i].y)!=2) return 0; }
    sort(pts.begin(), pts.end(), [](const P&a,const P&b){ return a.x<b.x || (a.x==b.x && a.y<b.y); });
    // Andrew 单调链
    vector<P> h;
    for(int i=0;i<n;i++){
        while(h.size()>=2 && cross(h[h.size()-2], h.back(), pts[i])<=0) h.pop_back();
        h.push_back(pts[i]);
    }
    size_t lower=h.size();
    for(int i=n-2;i>=0;i--){
        while(h.size()>lower && cross(h[h.size()-2], h.back(), pts[i])<=0) h.pop_back();
        h.push_back(pts[i]);
    }
    h.pop_back();   // 去掉重复的起点
    int H=h.size();
    if(H==1){ printf("0\n"); return 0; }
    if(H==2){ printf("%lld\n", dist2(h[0],h[1])); return 0; }
    // 旋转卡壳
    ll best=0;
    int j=1;
    for(int i=0;i<H;i++){
        int ni=(i+1)%H;
        while(true){
            int nj=(j+1)%H;
            ll cur = cross(h[i], h[ni], h[j]);
            ll nxt = cross(h[i], h[ni], h[nj]);
            if(nxt>cur) j=nj; else break;
            if(nj==i) break;
        }
        best=max(best, dist2(h[i],h[j]));
        best=max(best, dist2(h[ni],h[j]));
    }
    printf("%lld\n", best);
    return 0;
}
