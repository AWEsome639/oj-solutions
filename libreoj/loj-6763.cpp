#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Ev { int op,l,r,i; ll x; int t; };
int n,m;
vector<vector<int>> nt;
vector<vector<ll>> nx;
void add(int node,int l,int r,int ql,int qr,int t,ll x){
    if(ql<=l&&r<=qr){ nt[node].push_back(t); nx[node].push_back(x); return; }
    int mid=(l+r)/2;
    if(ql<=mid) add(node*2,l,mid,ql,qr,t,x);
    if(qr>mid) add(node*2+1,mid+1,r,ql,qr,t,x);
}
vector<int> path;
void collect(int node,int l,int r,int pos){
    path.push_back(node);
    if(l==r) return;
    int mid=(l+r)/2;
    if(pos<=mid) collect(node*2,l,mid,pos);
    else collect(node*2+1,mid+1,r,pos);
}
ll cum(int T){
    ll s=0;
    for(int node:path){
        const vector<int>& v=nt[node];
        int k=upper_bound(v.begin(),v.end(),T)-v.begin();
        s+=nx[node][k];
    }
    return s;
}
int main(){
    scanf("%d %d",&n,&m);
    vector<Ev> evs(m+1);
    nt.resize(4*n+5); nx.resize(4*n+5);
    for(int t=1;t<=m;t++){
        int op; scanf("%d",&op);
        if(op==0){
            int l,r; ll x; scanf("%d %d %lld",&l,&r,&x);
            evs[t]={op,l,r,0,x,t};
            add(1,1,n,l,r,t,x);
        }else{
            int i; scanf("%d",&i);
            evs[t]={op,0,0,i,0,t};
        }
    }
    for(size_t k=0;k<nx.size();k++){
        ll s=0;
        for(size_t j=0;j<nx[k].size();j++){ ll x=nx[k][j]; s+=x; nx[k][j]=s; }
        nx[k].insert(nx[k].begin(),0);
    }
    for(int t=1;t<=m;t++){
        if(evs[t].op!=1) continue;
        path.clear();
        collect(1,1,n,evs[t].i);
        ll X=cum(t);
        if(X==0){ printf("%d\n",t); continue; }
        ll target=(X+1)/2;
        int lo=0, hi=t, tau=0;
        while(lo<=hi){
            int mid=(lo+hi)/2;
            if(cum(mid)>=target){ tau=mid; hi=mid-1; }
            else lo=mid+1;
        }
        printf("%d\n",t-tau);
    }
    return 0;
}
// Time: O(m log n + q log m log n), Memory: O(m log n)
