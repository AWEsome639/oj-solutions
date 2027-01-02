#include <bits/stdc++.h>
static int sz;
static std::vector<int> mx, lz;
static void build(int q, const std::vector<int>& v){
    sz=1; while(sz<q) sz<<=1;
    mx.assign(2*sz, -1000000000); lz.assign(2*sz, 0);
    for(int i=0;i<q;i++) mx[sz+i]=v[i];
    for(int i=sz-1;i>=1;i--) mx[i]=std::max(mx[2*i],mx[2*i+1]);
}
static void push(int p){
    if(lz[p]){
        for(int c=2*p;c<=2*p+1;c++){ mx[c]+=lz[p]; lz[c]+=lz[p]; }
        lz[p]=0;
    }
}
static void add(int p,int lo,int hi,int l,int r,int val){
    if(r<lo||hi<l) return;
    if(l<=lo&&hi<=r){ mx[p]+=val; lz[p]+=val; return; }
    push(p);
    int mid=(lo+hi)/2;
    add(2*p,lo,mid,l,r,val); add(2*p+1,mid+1,hi,l,r,val);
    mx[p]=std::max(mx[2*p],mx[2*p+1]);
}
static int firstGE(int p,int lo,int hi,int val){
    if(mx[p]<val) return -1;
    if(lo==hi) return lo;
    push(p);
    int mid=(lo+hi)/2;
    int res=firstGE(2*p,lo,mid,val);
    if(res>=0) return res;
    return firstGE(2*p+1,mid+1,hi,val);
}
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    std::vector<int> L(N),R(N);
    for(int i=0;i<N;i++) scanf("%d %d",&L[i],&R[i]);
    int Q; if(scanf("%d",&Q)!=1) return 0;
    std::vector<int> X(Q);
    for(int i=0;i<Q;i++) scanf("%d",&X[i]);
    std::vector<std::pair<int,int>> ord(Q);
    for(int i=0;i<Q;i++) ord[i]={X[i],i};
    std::sort(ord.begin(),ord.end());
    std::vector<int> sv(Q);
    for(int i=0;i<Q;i++) sv[i]=ord[i].first;
    build(Q,sv);
    for(int i=0;i<N;i++){
        int l=firstGE(1,0,sz-1,L[i]);
        if(l<0||l>=Q) continue;
        int r=firstGE(1,0,sz-1,R[i]+1);
        int rr = (r<0)? Q-1 : r-1;
        if(rr>=l) add(1,0,sz-1,l,rr,1);
    }
    std::vector<int> ans(Q);
    std::vector<int> fin(Q);
    for(int i=0;i<Q;i++){
        int idx=sz+i; int acc=0; int p=idx;
        while(p>=1){ acc+=lz[p]; p>>=1; }
        fin[i]=sv[i]+acc;
    }
    for(int i=0;i<Q;i++) ans[ord[i].second]=fin[i];
    for(int i=0;i<Q;i++) printf("%d\n",ans[i]);
    return 0;
}
