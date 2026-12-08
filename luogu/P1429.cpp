#include <cstdio>
#include <vector>
#include <algorithm>
#include <cmath>
using namespace std;
typedef long long ll;
struct P{ ll x,y; };
vector<P> pts, buf;
ll best;
ll d2(const P&a,const P&b){ ll dx=a.x-b.x, dy=a.y-b.y; return dx*dx+dy*dy; }
bool cmpx(const P&a,const P&b){ return a.x<b.x || (a.x==b.x && a.y<b.y); }
bool cmpy(const P&a,const P&b){ return a.y<b.y; }
void solve(int l,int r){
    if(r-l<=3){
        for(int i=l;i<=r;i++)for(int j=i+1;j<=r;j++) best=min(best,d2(pts[i],pts[j]));
        sort(pts.begin()+l, pts.begin()+r+1, cmpy);
        return;
    }
    int mid=(l+r)/2;
    ll midx=pts[mid].x;
    solve(l,mid); solve(mid+1,r);
    // 合并按 y 有序
    int i=l,j=mid+1,k=0;
    while(i<=mid && j<=r) buf[k++] = (pts[i].y<=pts[j].y)? pts[i++] : pts[j++];
    while(i<=mid) buf[k++]=pts[i++];
    while(j<=r) buf[k++]=pts[j++];
    for(int t=0;t<k;t++) pts[l+t]=buf[t];
    // 带状区域
    vector<P> strip;
    for(int t=l;t<=r;t++){
        ll dx=pts[t].x-midx;
        if(dx*dx<best) strip.push_back(pts[t]);
    }
    for(size_t a=0;a<strip.size();a++)
        for(size_t b=a+1;b<strip.size() && b<=a+7;b++)
            best=min(best,d2(strip[a],strip[b]));
}
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    pts.resize(n); buf.resize(n);
    for(int i=0;i<n;i++){ if(scanf("%lld %lld",&pts[i].x,&pts[i].y)!=2) return 0; }
    sort(pts.begin(), pts.end(), cmpx);
    best=d2(pts[0],pts[1]);
    solve(0,n-1);
    printf("%.4f\n", sqrt((double)best));
    return 0;
}
