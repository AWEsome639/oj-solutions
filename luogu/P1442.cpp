#include <cstdio>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;
typedef long long ll;
const ll INF=(ll)4e18;
int N;               // 压缩后坐标数
vector<int> tag;     // 线段树 lazy：区间赋值（平台 id），-1 表示无
void build(int sz){ N=sz; tag.assign(4*sz+5, -1); }
void assign(int node,int l,int r,int ql,int qr,int v){
    if(ql<=l && r<=qr){ tag[node]=v; return; }
    int mid=(l+r)>>1;
    if(tag[node]!=-1){ tag[node*2]=tag[node*2+1]=tag[node]; tag[node]=-1; }  // 下推
    if(ql<=mid) assign(node*2,l,mid,ql,qr,v);
    if(qr>mid)  assign(node*2+1,mid+1,r,ql,qr,v);
}
int query(int node,int l,int r,int pos){
    if(tag[node]!=-1 || l==r) return tag[node];
    int mid=(l+r)>>1;
    return (pos<=mid)? query(node*2,l,mid,pos) : query(node*2+1,mid+1,r,pos);
}
int main(){
    int n; ll h, x0, y0;
    if(scanf("%d %lld",&n,&h)!=2)return 0;
    if(scanf("%lld %lld",&x0,&y0)!=2)return 0;
    vector<ll> ph(n), pl(n), pr(n);
    vector<ll> xs;
    xs.push_back(x0);
    for(int i=0;i<n;i++){
        if(scanf("%lld %lld %lld",&ph[i],&pl[i],&pr[i])!=3) return 0;
        xs.push_back(pl[i]); xs.push_back(pr[i]);
    }
    sort(xs.begin(), xs.end()); xs.erase(unique(xs.begin(),xs.end()), xs.end());
    int M=xs.size();
    auto idx=[&](ll v){ return (int)(lower_bound(xs.begin(),xs.end(),v)-xs.begin()); };
    vector<int> ord(n);
    for(int i=0;i<n;i++) ord[i]=i;
    sort(ord.begin(), ord.end(), [&](int a,int b){ return ph[a]<ph[b]; });
    build(M);
    vector<ll> tL(n, INF), tR(n, INF);
    int p=0;
    while(p<n){
        int q=p;
        while(q<n && ph[ord[q]]==ph[ord[p]]) q++;
        // 先统一查询（同高度互不视为“下方”）
        for(int t=p;t<q;t++){
            int i=ord[t];
            for(int side=0;side<2;side++){
                ll x = side? pr[i] : pl[i];
                int id = idx(x);
                int j = query(1,0,M-1,id);
                ll res=INF;
                if(j==-1){
                    if(ph[i]<=h) res=ph[i];     // 直接落地
                } else {
                    ll d=ph[i]-ph[j];
                    if(d<=h){
                        ll c1=(x-pl[j])+tL[j];
                        ll c2=(pr[j]-x)+tR[j];
                        ll best=min(c1,c2);
                        if(best<INF/2) res=d+best;
                    }
                }
                if(side==0) tL[i]=res; else tR[i]=res;
            }
        }
        // 再插入（开区间：只覆盖严格内部）
        for(int t=p;t<q;t++){
            int i=ord[t];
            int L=idx(pl[i])+1, R=idx(pr[i])-1;
            if(L<=R) assign(1,0,M-1,L,R,i);
        }
        p=q;
    }
    // 起点
    int bestP=-1;
    for(int i=0;i<n;i++){
        if(ph[i]<y0 && pl[i]<x0 && x0<pr[i]){
            if(bestP==-1 || ph[i]>ph[bestP]) bestP=i;
        }
    }
    ll ans;
    if(bestP==-1){
        ans = (y0<=h)? y0 : INF;
    } else {
        int p0=bestP;
        ll d=y0-ph[p0];
        if(d>h) ans=INF;
        else{
            ll c1=(x0-pl[p0])+tL[p0];
            ll c2=(pr[p0]-x0)+tR[p0];
            ll b=min(c1,c2);
            ans = (b>=INF/2)? INF : d+b;
        }
    }
    printf("%lld\n", ans>=INF/2? -1 : ans);
    return 0;
}
