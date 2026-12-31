#include <bits/stdc++.h>
using namespace std;
static const int LIM = 10000000;
static vector<char> isP;
static int N;
static vector<int> cnt_, lazy_;
static inline int pc(int v){ return (v>=2 && v<=LIM && isP[v]) ? 1 : 0; }
static void build(int node,int l,int r,const vector<int>&a){
    if(l==r){ lazy_[node]=a[l]; cnt_[node]=pc(a[l]); return; }
    int m=(l+r)>>1; build(node<<1,l,m,a); build(node<<1|1,m+1,r,a); cnt_[node]=cnt_[node<<1]+cnt_[node<<1|1];
}
static inline void applyAssign(int node,int l,int r,int v){ lazy_[node]=v; cnt_[node]= pc(v)? (r-l+1):0; }
static inline void push(int node,int l,int r){
    if(l==r) return;
    if(lazy_[node]!=-1){ int m=(l+r)>>1; applyAssign(node<<1,l,m,lazy_[node]); applyAssign(node<<1|1,m+1,r,lazy_[node]); lazy_[node]=-1; }
}
static void assignRange(int node,int l,int r,int ql,int qr,int v){
    if(ql<=l && r<=qr){ applyAssign(node,l,r,v); return; }
    push(node,l,r);
    int m=(l+r)>>1;
    if(ql<=m) assignRange(node<<1,l,m,ql,qr,v);
    if(qr>m) assignRange(node<<1|1,m+1,r,ql,qr,v);
    cnt_[node]=cnt_[node<<1]+cnt_[node<<1|1];
}
static void addPoint(int node,int l,int r,int idx,int v){
    if(l==r){ int nv = lazy_[node] + v; applyAssign(node,l,r,nv); return; }
    push(node,l,r);
    int m=(l+r)>>1;
    if(idx<=m) addPoint(node<<1,l,m,idx,v); else addPoint(node<<1|1,m+1,r,idx,v);
    cnt_[node]=cnt_[node<<1]+cnt_[node<<1|1];
}
static int queryRange(int node,int l,int r,int ql,int qr){
    if(ql<=l && r<=qr) return cnt_[node];
    push(node,l,r);
    int m=(l+r)>>1, res=0;
    if(ql<=m) res+=queryRange(node<<1,l,m,ql,qr);
    if(qr>m) res+=queryRange(node<<1|1,m+1,r,ql,qr);
    return res;
}
int main(){
    isP.assign(LIM+1, 1);
    isP[0]=isP[1]=0;
    for(int i=2;(long long)i*i<=LIM;i++) if(isP[i]) for(long long j=(long long)i*i;j<=LIM;j+=i) isP[j]=0;
    int Q; if(scanf("%d %d",&N,&Q)!=2) return 0;
    vector<int> a(N);
    for(int i=0;i<N;i++) scanf("%d",&a[i]);
    cnt_.assign(4*N+5,0); lazy_.assign(4*N+5,-1);
    build(1,0,N-1,a);
    char op[4];
    while(Q--){
        scanf("%s",op);
        if(op[0]=='A'){ int v,l; scanf("%d %d",&v,&l); l--; addPoint(1,0,N-1,l,v); }
        else if(op[0]=='R'){ int x,u,r; scanf("%d %d %d",&x,&u,&r); assignRange(1,0,N-1,u-1,r-1,x); }
        else { int l,r; scanf("%d %d",&l,&r); printf("%d\n", queryRange(1,0,N-1,l-1,r-1)); }
    }
    return 0;
}
