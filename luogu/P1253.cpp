#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
const ll NEG=-(ll)4e18;
int n,q;
vector<ll> mx, add_, set_;
void build(int node,int l,int r){
    set_[node]=NEG; add_[node]=0;
    if(l==r){ return; }
    int mid=(l+r)>>1;
    build(node<<1,l,mid); build(node<<1|1,mid+1,r);
}
void applySet(int node,ll v){ set_[node]=v; add_[node]=0; mx[node]=v; }
void applyAdd(int node,ll v){ if(set_[node]!=NEG) set_[node]+=v; else add_[node]+=v; mx[node]+=v; }
void pushDown(int node){
    if(set_[node]!=NEG){
        applySet(node<<1,set_[node]);
        applySet(node<<1|1,set_[node]);
        set_[node]=NEG;
    }
    if(add_[node]!=0){
        applyAdd(node<<1,add_[node]);
        applyAdd(node<<1|1,add_[node]);
        add_[node]=0;
    }
}
void updSet(int node,int l,int r,int ql,int qr,ll v){
    if(ql<=l&&r<=qr){ applySet(node,v); return; }
    pushDown(node);
    int mid=(l+r)>>1;
    if(ql<=mid) updSet(node<<1,l,mid,ql,qr,v);
    if(qr>mid) updSet(node<<1|1,mid+1,r,ql,qr,v);
    mx[node]=max(mx[node<<1], mx[node<<1|1]);
}
void updAdd(int node,int l,int r,int ql,int qr,ll v){
    if(ql<=l&&r<=qr){ applyAdd(node,v); return; }
    pushDown(node);
    int mid=(l+r)>>1;
    if(ql<=mid) updAdd(node<<1,l,mid,ql,qr,v);
    if(qr>mid) updAdd(node<<1|1,mid+1,r,ql,qr,v);
    mx[node]=max(mx[node<<1], mx[node<<1|1]);
}
ll query(int node,int l,int r,int ql,int qr){
    if(ql<=l&&r<=qr) return mx[node];
    pushDown(node);
    int mid=(l+r)>>1; ll res=NEG;
    if(ql<=mid) res=max(res, query(node<<1,l,mid,ql,qr));
    if(qr>mid) res=max(res, query(node<<1|1,mid+1,r,ql,qr));
    return res;
}
int main(){
    if(scanf("%d %d",&n,&q)!=2)return 0;
    int sz=4*n+5;
    mx.assign(sz,NEG); add_.assign(sz,0); set_.assign(sz,NEG);
    // 用点更新建树：直接逐个 set
    for(int i=1;i<=n;i++){
        ll x; if(scanf("%lld",&x)!=1) return 0;
        // 初始把每个位置设为 x：借用 updSet 单点
        // 需要先建树结构（set_ 已全 NEG），可直接用区间 set 单点
        // 但父节点 mx 需要更新 —— 用 updSet(i,i) 即可
        updSet(1,1,n,i,i,x);
    }
    while(q--){
        int op; if(scanf("%d",&op)!=1) return 0;
        if(op==1){ int l,r; ll x; if(scanf("%d %d %lld",&l,&r,&x)!=3) return 0; updSet(1,1,n,l,r,x); }
        else if(op==2){ int l,r; ll x; if(scanf("%d %d %lld",&l,&r,&x)!=3) return 0; updAdd(1,1,n,l,r,x); }
        else { int l,r; if(scanf("%d %d",&l,&r)!=2) return 0; printf("%lld\n", query(1,1,n,l,r)); }
    }
    return 0;
}
