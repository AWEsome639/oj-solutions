#include <bits/stdc++.h>
using namespace std;
int W;
vector<int> seg, lz;
void build(int node,int l,int r,int init){
    lz[node]=-1;
    if(l==r){ seg[node]=init; return; }
    int m=(l+r)>>1;
    build(node*2,l,m,init); build(node*2+1,m+1,r,init);
    seg[node]=min(seg[node*2],seg[node*2+1]);
}
void push(int node){
    if(lz[node]!=-1){
        seg[node*2]=lz[node]; lz[node*2]=lz[node];
        seg[node*2+1]=lz[node]; lz[node*2+1]=lz[node];
        lz[node]=-1;
    }
}
void assign_(int node,int l,int r,int ql,int qr,int v){
    if(qr<l||r<ql) return;
    if(ql<=l&&r<=qr){ seg[node]=v; lz[node]=v; return; }
    push(node);
    int m=(l+r)>>1;
    assign_(node*2,l,m,ql,qr,v); assign_(node*2+1,m+1,r,ql,qr,v);
    seg[node]=min(seg[node*2],seg[node*2+1]);
}
int qmin(int node,int l,int r,int ql,int qr){
    if(qr<l||r<ql) return INT_MAX;
    if(ql<=l&&r<=qr) return seg[node];
    push(node);
    int m=(l+r)>>1;
    return min(qmin(node*2,l,m,ql,qr), qmin(node*2+1,m+1,r,ql,qr));
}
int main(){
    int H,N; scanf("%d %d %d",&H,&W,&N);
    vector<int> R(N),C(N),L(N),idx(N);
    for(int i=0;i<N;i++){ scanf("%d %d %d",&R[i],&C[i],&L[i]); idx[i]=i; }
    sort(idx.begin(),idx.end(),[&R](int a,int b){ return R[a]>R[b]; });
    seg.assign(4*W+4,0); lz.assign(4*W+4,-1);
    build(1,1,W,H+1);
    vector<int> ans(N);
    for(int k=0;k<N;k++){
        int i=idx[k];
        int c=C[i], l=L[i];
        int m=qmin(1,1,W,c,c+l-1);
        int r=m-1; if(r>H) r=H;
        ans[i]=r;
        assign_(1,1,W,c,c+l-1,r);
    }
    for(int i=0;i<N;i++) printf("%d\n",ans[i]);
    return 0;
}
