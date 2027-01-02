#include <bits/stdc++.h>
using namespace std;
int W;
vector<int> seg,lazy;
void build(int node,int l,int r){seg[node]=0;lazy[node]=-1;if(l<r){int m=(l+r)/2;build(2*node,l,m);build(2*node+1,m+1,r);}}
void push(int node){if(lazy[node]!=-1){seg[2*node]=seg[2*node+1]=lazy[2*node]=lazy[2*node+1]=lazy[node];lazy[node]=-1;}}
int qmax(int node,int l,int r,int ql,int qr){if(qr<l||r<ql)return -1;if(ql<=l&&r<=qr)return seg[node];push(node);int m=(l+r)/2;return max(qmax(2*node,l,m,ql,qr),qmax(2*node+1,m+1,r,ql,qr));}
void assign_(int node,int l,int r,int ql,int qr,int v){if(qr<l||r<ql)return;if(ql<=l&&r<=qr){seg[node]=v;lazy[node]=v;return;}push(node);int m=(l+r)/2;assign_(2*node,l,m,ql,qr,v);assign_(2*node+1,m+1,r,ql,qr,v);seg[node]=max(seg[2*node],seg[2*node+1]);}
int main(){scanf("%d",&W);int N;scanf("%d",&N);seg.assign(4*W+5,0);lazy.assign(4*W+5,-1);build(1,0,W-1);
 for(int i=0;i<N;i++){int l,r;scanf("%d %d",&l,&r);l--;r--;int h=qmax(1,0,W-1,l,r);printf("%d\n",h+1);assign_(1,0,W-1,l,r,h+1);}
 return 0;}
