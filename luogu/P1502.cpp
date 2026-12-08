// P1502 窗口的星星
// 星星 (x,y,l)：能让它落在窗口内部的窗口左下角 (X,Y) 满足 x-W < X < x 且 y-H < Y < y。
// 由于坐标都是整数、边长也是整数，等价的整数条件是 X∈[x-W+1, x]、Y∈[y-H+1, y]。
// 于是问题变成：n 个加权矩形求最大覆盖权值 —— 扫描线 + 线段树（区间加、全局 max）。
#include <cstdio>
#include <algorithm>
#include <vector>
using namespace std;
struct Ev{ long long x; int l, r; long long w; bool operator<(const Ev&o) const { return x<o.x; } };
static vector<long long> ys;          // 压缩后的 y 坐标
static int M;                          // 叶子数
static vector<long long> mx, lazy;
static void build(int p,int l,int r){
    mx[p]=lazy[p]=0;
    if(l==r) return;
    int mid=(l+r)>>1;
    build(p<<1,l,mid); build(p<<1|1,mid+1,r);
}
static void push(int p){
    if(lazy[p]){
        mx[p<<1]+=lazy[p]; lazy[p<<1]+=lazy[p];
        mx[p<<1|1]+=lazy[p]; lazy[p<<1|1]+=lazy[p];
        lazy[p]=0;
    }
}
static void upd(int p,int l,int r,int ql,int qr,long long v){
    if(ql<=l && r<=qr){ mx[p]+=v; lazy[p]+=v; return; }
    push(p);
    int mid=(l+r)>>1;
    if(ql<=mid) upd(p<<1,l,mid,ql,qr,v);
    if(qr>mid) upd(p<<1|1,mid+1,r,ql,qr,v);
    mx[p]=max(mx[p<<1], mx[p<<1|1]);
}
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n; long long W,H;
        if(scanf("%d %lld %lld",&n,&W,&H)!=3) return 0;
        vector<Ev> evs; evs.reserve(2*n);
        ys.clear(); ys.reserve(2*n);
        for(int i=0;i<n;i++){
            long long x,y,l;
            scanf("%lld %lld %lld",&x,&y,&l);
            long long y1=y-H+1, y2=y;
            long long x1=x-W+1, x2=x;
            evs.push_back({x1, 0, 0, l});
            evs[evs.size()-1].l=(int)y1; evs[evs.size()-1].r=(int)y2;
            evs.push_back({x2+1, 0, 0, -l});
            evs[evs.size()-1].l=(int)y1; evs[evs.size()-1].r=(int)y2;
            ys.push_back(y1); ys.push_back(y2);
        }
        if(n==0){ printf("0\n"); continue; }
        sort(ys.begin(), ys.end());
        ys.erase(unique(ys.begin(), ys.end()), ys.end());
        M=(int)ys.size();
        mx.assign(4*M+5,0); lazy.assign(4*M+5,0);
        build(1,0,M-1);
        sort(evs.begin(), evs.end());
        long long ans=0;
        size_t i=0;
        while(i<evs.size()){
            long long cx=evs[i].x;
            while(i<evs.size() && evs[i].x==cx){
                int lo=(int)(lower_bound(ys.begin(),ys.end(),(long long)evs[i].l)-ys.begin());
                int hi=(int)(lower_bound(ys.begin(),ys.end(),(long long)evs[i].r)-ys.begin());
                upd(1,0,M-1,lo,hi,evs[i].w);
                i++;
            }
            if(mx[1]>ans) ans=mx[1];
        }
        printf("%lld\n", ans);
    }
    return 0;
}
