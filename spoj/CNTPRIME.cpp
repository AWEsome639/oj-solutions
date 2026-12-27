#include <bits/stdc++.h>
using namespace std;
static const int MAXV = 1000000;
static bool isPrime[MAXV+1];
static int seg[40005];
static int lazy[40005];
static int n;
static void build(int node,int l,int r,const vector<int>& a){
    lazy[node]=-1;
    if(l==r){ seg[node]=isPrime[a[l]]?1:0; return; }
    int mid=(l+r)/2;
    build(node*2,l,mid,a);
    build(node*2+1,mid+1,r,a);
    seg[node]=seg[node*2]+seg[node*2+1];
}
static void apply(int node,int l,int r,int v){
    seg[node] = isPrime[v] ? (r-l+1) : 0;
    lazy[node]=v;
}
static void push(int node,int l,int r){
    if(lazy[node]!=-1 && l!=r){
        int mid=(l+r)/2;
        apply(node*2,l,mid,lazy[node]);
        apply(node*2+1,mid+1,r,lazy[node]);
        lazy[node]=-1;
    }
}
static void update(int node,int l,int r,int ql,int qr,int v){
    if(ql<=l && r<=qr){ apply(node,l,r,v); return; }
    push(node,l,r);
    int mid=(l+r)/2;
    if(ql<=mid) update(node*2,l,mid,ql,qr,v);
    if(qr>mid) update(node*2+1,mid+1,r,ql,qr,v);
    seg[node]=seg[node*2]+seg[node*2+1];
}
static int query(int node,int l,int r,int ql,int qr){
    if(ql<=l && r<=qr) return seg[node];
    push(node,l,r);
    int mid=(l+r)/2, res=0;
    if(ql<=mid) res+=query(node*2,l,mid,ql,qr);
    if(qr>mid) res+=query(node*2+1,mid+1,r,ql,qr);
    return res;
}
int main(){
    memset(isPrime,true,sizeof(isPrime));
    isPrime[0]=isPrime[1]=false;
    for(int i=2;(long long)i*i<=MAXV;i++) if(isPrime[i])
        for(int j=i*i;j<=MAXV;j+=i) isPrime[j]=false;
    int T;
    if(scanf("%d",&T)!=1) return 0;
    for(int tc=1;tc<=T;tc++){
        int q;
        scanf("%d %d",&n,&q);
        vector<int> a(n);
        for(int i=0;i<n;i++) scanf("%d",&a[i]);
        build(1,0,n-1,a);
        printf("Case %d:\n", tc);
        for(int i=0;i<q;i++){
            int op; scanf("%d",&op);
            if(op==0){
                int x,y,v; scanf("%d %d %d",&x,&y,&v);
                update(1,0,n-1,x-1,y-1,v);
            } else {
                int x,y; scanf("%d %d",&x,&y);
                printf("%d\n", query(1,0,n-1,x-1,y-1));
            }
        }
    }
    return 0;
}
