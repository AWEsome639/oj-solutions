#include <bits/stdc++.h>
using namespace std;

int n,m,k;
vector<int> w, op, L, R;
vector<int> sum, lazy;

void build(int node,int l,int r,int x){
    lazy[node]=-1;
    if(l==r){ sum[node]=(w[l]<=x)?1:0; return; }
    int mid=(l+r)/2;
    build(node*2,l,mid,x); build(node*2+1,mid+1,r,x);
    sum[node]=sum[node*2]+sum[node*2+1];
}
void apply(int node,int l,int r,int v){ sum[node]=v*(r-l+1); lazy[node]=v; }
void push(int node,int l,int r){
    if(lazy[node]!=-1){
        int mid=(l+r)/2;
        apply(node*2,l,mid,lazy[node]);
        apply(node*2+1,mid+1,r,lazy[node]);
        lazy[node]=-1;
    }
}
void assign(int node,int l,int r,int ql,int qr,int v){
    if(ql>qr) return;
    if(ql<=l&&r<=qr){ apply(node,l,r,v); return; }
    push(node,l,r);
    int mid=(l+r)/2;
    if(ql<=mid) assign(node*2,l,mid,ql,qr,v);
    if(qr>mid) assign(node*2+1,mid+1,r,ql,qr,v);
    sum[node]=sum[node*2]+sum[node*2+1];
}
int query(int node,int l,int r,int ql,int qr){
    if(ql<=l&&r<=qr) return sum[node];
    push(node,l,r);
    int mid=(l+r)/2, res=0;
    if(ql<=mid) res+=query(node*2,l,mid,ql,qr);
    if(qr>mid) res+=query(node*2+1,mid+1,r,ql,qr);
    return res;
}

bool check(int x){
    build(1,1,n,x);
    for(int i=0;i<m;i++){
        int l=L[i],r=R[i];
        int c=query(1,1,n,l,r);
        if(op[i]==0){
            assign(1,1,n,l,l+c-1,1);
            assign(1,1,n,l+c,r,0);
        } else {
            assign(1,1,n,l,r-c,0);
            assign(1,1,n,r-c+1,r,1);
        }
    }
    return query(1,1,n,k,k)==1;
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin >> n >> m >> k;
    w.assign(n+1,0);
    for(int i=1;i<=n;i++) cin >> w[i];
    op.assign(m,0); L.assign(m,0); R.assign(m,0);
    for(int i=0;i<m;i++) cin >> op[i] >> L[i] >> R[i];
    sum.assign(4*n+5,0); lazy.assign(4*n+5,-1);
    int lo=1, hi=n, ans=n;
    while(lo<=hi){
        int mid=(lo+hi)/2;
        if(check(mid)){ ans=mid; hi=mid-1; }
        else lo=mid+1;
    }
    cout << ans << '\n';
    return 0;
}
// Time: O(m log^2 n), Memory: O(n)
