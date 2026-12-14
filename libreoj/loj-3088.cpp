#include <bits/stdc++.h>
using namespace std;
const int MOD=998244353;
long long pw(long long a,long long b){ long long r=1; a%=MOD; while(b){ if(b&1)r=r*a%MOD; a=a*a%MOD; b>>=1; } return r; }
const int N=50005;
int n,Q; long long k;
vector<int> g[N];
int par[N], dep[N], siz[N], heavy[N], top[N], pos[N], timer;
long long coef[N];
void dfs1(int u,int p){
    siz[u]=1; par[u]=p; int mx=0;
    for(int v:g[u]){
        if(v==p) continue;
        dep[v]=dep[u]+1;
        dfs1(v,u);
        siz[u]+=siz[v];
        if(siz[v]>mx){mx=siz[v]; heavy[u]=v;}
    }
}
void dfs2(int u,int t){
    top[u]=t; pos[u]=++timer;
    if(heavy[u]) dfs2(heavy[u],t);
    for(int v:g[u]) if(v!=par[u] && v!=heavy[u]) dfs2(v,v);
}
long long sumW[4*N], sumVC[4*N], lazy[4*N];
void buildW(int node,int l,int r,vector<long long>& wpos){
    sumVC[node]=0; lazy[node]=0;
    if(l==r){ sumW[node]=wpos[l]; return; }
    int mid=(l+r)/2;
    buildW(node*2,l,mid,wpos); buildW(node*2+1,mid+1,r,wpos);
    sumW[node]=(sumW[node*2]+sumW[node*2+1])%MOD;
}
void apply(int node,long long t){
    sumVC[node]=(sumVC[node]+t*sumW[node])%MOD;
    lazy[node]=(lazy[node]+t)%MOD;
}
void push(int node){
    if(lazy[node]){ apply(node*2,lazy[node]); apply(node*2+1,lazy[node]); lazy[node]=0; }
}
void upd(int node,int l,int r,int ql,int qr,long long t){
    if(ql<=l&&r<=qr){ apply(node,t); return; }
    push(node);
    int mid=(l+r)/2;
    if(ql<=mid) upd(node*2,l,mid,ql,qr,t);
    if(qr>mid) upd(node*2+1,mid+1,r,ql,qr,t);
    sumVC[node]=(sumVC[node*2]+sumVC[node*2+1])%MOD;
}
long long qry(int node,int l,int r,int ql,int qr){
    if(ql<=l&&r<=qr) return sumVC[node];
    push(node);
    int mid=(l+r)/2; long long res=0;
    if(ql<=mid) res+=qry(node*2,l,mid,ql,qr);
    if(qr>mid) res+=qry(node*2+1,mid+1,r,ql,qr);
    return res%MOD;
}
void updPath(int u){
    while(top[u]!=top[1]){ upd(1,1,n,pos[top[u]],pos[u],1); u=par[top[u]]; }
    upd(1,1,n,pos[1],pos[u],1);
}
long long qryPath(int u){
    long long res=0;
    while(top[u]!=top[1]){ res+=qry(1,1,n,pos[top[u]],pos[u]); u=par[top[u]]; }
    res+=qry(1,1,n,pos[1],pos[u]);
    return res%MOD;
}
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin>>n>>Q>>k;
    for(int i=2;i<=n;i++){ int f; cin>>f; g[f].push_back(i); g[i].push_back(f); }
    dep[1]=1; dfs1(1,0); dfs2(1,1);
    vector<long long> w(n+1), wpos(n+1);
    for(int i=1;i<=n;i++) w[i]=pw(dep[i],k);
    coef[1]=w[1];
    for(int i=2;i<=n;i++) coef[i]=(w[i]-w[par[i]]+MOD)%MOD;
    for(int i=1;i<=n;i++) wpos[pos[i]]=coef[i];
    buildW(1,1,n,wpos);
    vector<tuple<int,int,int>> qs(Q);
    for(int i=0;i<Q;i++){ int x,y; cin>>x>>y; qs[i]=make_tuple(x,y,i); }
    sort(qs.begin(),qs.end());
    vector<long long> ans(Q);
    int ptr=1;
    for(auto &q:qs){
        int x=get<0>(q), y=get<1>(q), id=get<2>(q);
        while(ptr<=x){ updPath(ptr); ptr++; }
        ans[id]=qryPath(y);
    }
    for(int i=0;i<Q;i++) cout<<ans[i]<<"\n";
    return 0;
}
// Time: O((n+Q) log^2 n), Memory: O(n)
