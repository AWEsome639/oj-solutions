#include <bits/stdc++.h>
using namespace std;
int n;
vector<vector<int>> g;
vector<int> tin, tout, par, dep, echild;
vector<long long> bit;
static void upd(int i,long long v){ for(;i<=n;i+=i&(-i)) bit[i]+=v; }
static long long qry(int i){ long long s=0; for(;i>0;i-=i&(-i)) s+=bit[i]; return s; }
int main(){
    scanf("%d",&n);
    g.assign(n+1,{});
    vector<pair<int,int>> edges(n);
    for(int i=1;i<=n-1;i++){ int u,v; scanf("%d %d",&u,&v); g[u].push_back(v); g[v].push_back(u); edges[i]={u,v}; }
    tin.assign(n+1,0); tout.assign(n+1,0); par.assign(n+1,0); dep.assign(n+1,0); echild.assign(n,0);
    bit.assign(n+1,0);
    int timer=0;
    vector<int> st; st.push_back(1); par[1]=0; dep[1]=0;
    vector<int> order; order.reserve(n);
    // iterative dfs
    vector<int> it(n+1,0), stack_;
    stack_.push_back(1); tin[1]=++timer; order.push_back(1);
    while(!stack_.empty()){
        int u=stack_.back();
        if(it[u] < (int)g[u].size()){
            int v=g[u][it[u]++];
            if(v==par[u]) continue;
            par[v]=u; dep[v]=dep[u]+1;
            tin[v]=++timer; order.push_back(v);
            stack_.push_back(v);
        } else {
            tout[u]=timer; stack_.pop_back();
        }
    }
    for(int i=1;i<=n-1;i++){
        int u=edges[i].first, v=edges[i].second;
        echild[i] = (par[v]==u) ? v : u;
    }
    for(int v=1;v<=n;v++) upd(tin[v], 1LL);
    long long total=n;
    int q; scanf("%d",&q);
    while(q--){
        int t; scanf("%d",&t);
        if(t==1){ int x; long long w; scanf("%d %lld",&x,&w); upd(tin[x],w); total+=w; }
        else { int y; scanf("%d",&y); int c=echild[y];
               long long s=qry(tout[c])-qry(tin[c]-1);
               printf("%lld\n", llabs(total-2*s)); }
    }
    return 0;
}
