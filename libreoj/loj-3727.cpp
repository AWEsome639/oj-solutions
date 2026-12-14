#include <bits/stdc++.h>
using namespace std;

int par[400005], sz[400005];
vector<int> mem[400005];
bool one[400005];

int find(int x){
    while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; }
    return x;
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n,m,q; cin>>n>>m>>q;
    vector<int> eu(m+1), ev(m+1);
    for(int i=1;i<=m;i++) cin>>eu[i]>>ev[i];
    vector<int> del(m+1,q+1);
    vector<int> opt(q+1,0), ored(q+1,0);
    vector<int> gcs;
    for(int t=1;t<=q;t++){
        string s; cin>>s;
        if(s=="GC"){ opt[t]=0; gcs.push_back(t); }
        else { opt[t]=1; int x; cin>>x; ored[t]=x; del[x]=t; }
    }
    vector<long long> a(n+1);
    for(int i=1;i<=n;i++) cin>>a[i];

    for(int i=1;i<=n;i++){ par[i]=i; sz[i]=1; mem[i].push_back(i); one[i]=false; }
    one[find(1)]=true;
    for(int e=1;e<=m;e++) if(del[e]==q+1){
        int u=find(eu[e]), v=find(ev[e]);
        if(u==v) continue;
        if(sz[u]<sz[v]) swap(u,v);
        bool mo=one[u]||one[v];
        par[v]=u; sz[u]+=sz[v]; one[u]=mo;
        for(int x:mem[v]) mem[u].push_back(x);
        mem[v].clear();
    }
    vector<int> conn(n+1,0);
    int r1=find(1);
    for(int x:mem[r1]) conn[x]=q+1;

    for(int t=q;t>=1;t--){
        if(opt[t]!=1) continue;
        int e=ored[t];
        int u=find(eu[e]), v=find(ev[e]);
        if(u==v) continue;
        if(sz[u]<sz[v]) swap(u,v);
        bool mo=one[u]||one[v];
        par[v]=u; sz[u]+=sz[v]; one[u]=mo;
        if(one[u] && !one[v]){
            for(int x:mem[v]) conn[x]=t-1;
        }
        for(int x:mem[v]) mem[u].push_back(x);
        mem[v].clear();
    }

    long long ans=0;
    for(int i=1;i<=n;i++){
        long long kill;
        auto it=upper_bound(gcs.begin(),gcs.end(),conn[i]);
        if(it==gcs.end()) kill=q+1;
        else kill=*it;
        ans+=a[i]*kill;
    }
    cout<<ans<<"\n";
    return 0;
}
// Time: O((n+m+q) alpha(n) + q log q), Memory: O(n+m)
