#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
vector<ll> d1,d2;
int n1,n2;
double g1(ll x){
    ll lo=lower_bound(d1.begin(),d1.end(),x)-d1.begin();      // 小于 x 的个数
    ll eq=upper_bound(d1.begin(),d1.end(),x)-d1.begin()-lo;   // 等于 x 的个数
    return (double)lo/n1 + 0.5*(double)eq/n1;
}
double g2(ll x){
    ll lo=lower_bound(d2.begin(),d2.end(),x)-d2.begin();
    ll eq=upper_bound(d2.begin(),d2.end(),x)-d2.begin()-lo;
    return (double)lo/n2 + 0.5*(double)eq/n2;
}
struct Pt{ double x,y; };
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    d1.resize(n);
    for(int i=0;i<n;i++){ if(scanf("%lld",&d1[i])!=1) return 0; }
    int m; if(scanf("%d",&m)!=1)return 0;
    d2.resize(m);
    for(int i=0;i<m;i++){ if(scanf("%lld",&d2[i])!=1) return 0; }
    sort(d1.begin(),d1.end()); sort(d2.begin(),d2.end());
    n1=n; n2=m;
    // 判定谁有优势
    double s12=0;
    for(auto x:d1) s12 += g2(x);   // score(d1,d2) 的平均
    s12/=n1;
    if(s12<0.5){ swap(d1,d2); swap(n1,n2); }   // 让 d1 有优势
    // 候选值
    vector<ll> cand;
    for(ll v:d1){ cand.push_back(v); if(v>1) cand.push_back(v-1); cand.push_back(v+1); }
    for(ll v:d2){ cand.push_back(v); if(v>1) cand.push_back(v-1); cand.push_back(v+1); }
    cand.push_back(1);
    sort(cand.begin(),cand.end()); cand.erase(unique(cand.begin(),cand.end()),cand.end());
    vector<Pt> pts;
    for(ll x:cand){
        double a=g1(x), b=g2(x);
        pts.push_back({a,b});
    }
    sort(pts.begin(), pts.end(), [](const Pt&u,const Pt&v){ return u.x<v.x || (u.x==v.x && u.y<v.y); });
    pts.erase(unique(pts.begin(), pts.end(), [](const Pt&u,const Pt&v){ return u.x==v.x && u.y==v.y; }), pts.end());
    // 凸包
    vector<Pt> h;
    auto cross=[&](const Pt&o,const Pt&a,const Pt&b){ return (a.x-o.x)*(b.y-o.y)-(a.y-o.y)*(b.x-o.x); };
    int sz=pts.size();
    for(int i=0;i<sz;i++){
        while(h.size()>=2 && cross(h[h.size()-2],h.back(),pts[i])<=1e-15) h.pop_back();
        h.push_back(pts[i]);
    }
    size_t lower=h.size();
    for(int i=sz-2;i>=0;i--){
        while(h.size()>lower && cross(h[h.size()-2],h.back(),pts[i])<=1e-15) h.pop_back();
        h.push_back(pts[i]);
    }
    if(h.size()>1) h.pop_back();
    int H=h.size();
    const double INF=1e18;
    // (a) 最小化 y，约束 x>=0.5
    double ansA=INF;
    for(int i=0;i<H;i++){
        if(h[i].x>=0.5-1e-12) ansA=min(ansA, h[i].y);
        int j=(i+1)%H;
        double x1=h[i].x,y1=h[i].y,x2=h[j].x,y2=h[j].y;
        if((x1-0.5)*(x2-0.5)<0){
            double t=(0.5-x1)/(x2-x1);
            ansA=min(ansA, y1+t*(y2-y1));
        }
    }
    // (b) 最大化 x，约束 y>=0.5
    double ansB=-INF;
    for(int i=0;i<H;i++){
        if(h[i].y>=0.5-1e-12) ansB=max(ansB, h[i].x);
        int j=(i+1)%H;
        double x1=h[i].x,y1=h[i].y,x2=h[j].x,y2=h[j].y;
        if((y1-0.5)*(y2-0.5)<0){
            double t=(0.5-y1)/(y2-y1);
            ansB=max(ansB, x1+t*(x2-x1));
        }
    }
    printf("%.9f %.9f\n", ansA, ansB);
    return 0;
}
