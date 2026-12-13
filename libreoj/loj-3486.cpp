#include <bits/stdc++.h>
using namespace std;
const int MAXN=200005;
int ls[MAXN*20], rs[MAXN*20], sum[MAXN*20], root[MAXN], tot=0;
int update(int prev,int l,int r,int pos){
    int cur=++tot;
    ls[cur]=ls[prev]; rs[cur]=rs[prev]; sum[cur]=sum[prev]+1;
    if(l==r) return cur;
    int mid=(l+r)/2;
    if(pos<=mid) ls[cur]=update(ls[prev],l,mid,pos);
    else rs[cur]=update(rs[prev],mid+1,r,pos);
    return cur;
}
int query(int u,int v,int l,int r,int ql,int qr){
    if(ql>r||qr<l) return 0;
    if(ql<=l&&r<=qr) return sum[v]-sum[u];
    int mid=(l+r)/2;
    return query(ls[u],ls[v],l,mid,ql,qr)+query(rs[u],rs[v],mid+1,r,ql,qr);
}
int main(){
    int n,q;
    scanf("%d %d",&n,&q);
    int V=n;
    root[0]=0;
    for(int i=1;i<=n;i++){
        int p; scanf("%d",&p);
        root[i]=update(root[i-1],1,V,p);
    }
    while(q--){
        int l,r; scanf("%d %d",&l,&r);
        int len=r-l+1;
        int lo=0, hi=len, ans=0;
        while(lo<=hi){
            int mid=(lo+hi)/2;
            if(mid==0){ ans=0; lo=mid+1; continue; }
            int c=query(root[l-1],root[r],1,V,mid,V);
            if(c>=mid){ ans=mid; lo=mid+1; }
            else hi=mid-1;
        }
        printf("%d\n",ans);
    }
    return 0;
}
// Time: O((n+q) log^2 n), Memory: O(n log n)
