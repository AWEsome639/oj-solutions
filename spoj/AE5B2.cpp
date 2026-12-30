#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
static int n;
static vector<int> tree, lazy, cnt;
static void build(int node,int l,int r){
    lazy[node]=0;
    if(l==r){ tree[node]=cnt[l]-l; return; }
    int mid=(l+r)/2;
    build(node*2,l,mid); build(node*2+1,mid+1,r);
    tree[node]=max(tree[node*2],tree[node*2+1]);
}
static void add(int node,int l,int r,int ql,int qr,int v){
    if(qr<l||r<ql) return;
    if(ql<=l&&r<=qr){ tree[node]+=v; lazy[node]+=v; return; }
    int mid=(l+r)/2;
    add(node*2,l,mid,ql,qr,v); add(node*2+1,mid+1,r,ql,qr,v);
    tree[node]=max(tree[node*2],tree[node*2+1])+lazy[node];
}
int main(){
    if(scanf("%d",&n)!=1) return 0;
    vector<int> a(n+1);
    cnt.assign(n+1,0);
    for(int i=1;i<=n;i++){ scanf("%d",&a[i]); cnt[a[i]]++; }
    for(int v=1;v<=n;v++) cnt[v]+=cnt[v-1];
    tree.assign(4*(n+2),0); lazy.assign(4*(n+2),0);
    build(1,1,n);
    printf(tree[1]<=0 ? "TAK\n" : "NIE\n");
    int m; scanf("%d",&m);
    for(int q=0;q<m;q++){
        int j,w; scanf("%d %d",&j,&w);
        int x=a[j];
        if(x<w) add(1,1,n,x,w-1,-1);
        else if(x>w) add(1,1,n,w,x-1,1);
        a[j]=w;
        printf(tree[1]<=0 ? "TAK\n" : "NIE\n");
    }
    return 0;
}
