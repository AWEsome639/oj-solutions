#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
static int N,M;
static vector<int> mn, lz;
static void build(int node,int l,int r,const vector<int>& c){
    if(l==r){ mn[node]=c[l]; return; }
    int mid=(l+r)>>1; build(node<<1,l,mid,c); build(node<<1|1,mid+1,r,c);
    mn[node]=min(mn[node<<1],mn[node<<1|1]);
}
static void push(int node){ if(lz[node]){ int v=lz[node]; lz[node]=0; mn[node<<1]+=v; lz[node<<1]+=v; mn[node<<1|1]+=v; lz[node<<1|1]+=v; } }
static void upd(int node,int l,int r,int ql,int qr,int v){
    if(ql<=l&&r<=qr){ mn[node]+=v; lz[node]+=v; return; }
    push(node); int mid=(l+r)>>1;
    if(ql<=mid) upd(node<<1,l,mid,ql,qr,v);
    if(qr>mid) upd(node<<1|1,mid+1,r,ql,qr,v);
    mn[node]=min(mn[node<<1],mn[node<<1|1]);
}
static int qry(int node,int l,int r,int ql,int qr){
    if(ql<=l&&r<=qr) return mn[node];
    push(node); int mid=(l+r)>>1, res=2000000000;
    if(ql<=mid) res=min(res,qry(node<<1,l,mid,ql,qr));
    if(qr>mid) res=min(res,qry(node<<1|1,mid+1,r,ql,qr));
    return res;
}
int main(){
    if(scanf("%d %d",&N,&M)!=2) return 0;
    vector<int> c(N+1); for(int i=1;i<=N;i++) scanf("%d",&c[i]);
    vector<pair<int,int>> req(M);
    for(int i=0;i<M;i++){ int a,b; if(scanf("%d %d",&a,&b)!=2) return 0; req[i]=make_pair(b,a); }
    sort(req.begin(),req.end());
    mn.assign(4*(size_t)(N+1)+8,0); lz.assign(4*(size_t)(N+1)+8,0);
    build(1,1,N,c);
    int ans=0;
    for(int i=0;i<M;i++){ int b=req[i].first, a=req[i].second; if(qry(1,1,N,a,b)>=1){ ans++; upd(1,1,N,a,b,-1); } }
    printf("%d\n", ans); return 0;}
