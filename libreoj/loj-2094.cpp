#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// ZJOI2016 resistor network.
// Pairs (u,v) whose S(u,v) is a two-terminal series-parallel graph.
// Decompose into vertex-biconnected components (blocks); block-cut structure is
// a tree. Within a block, series/parallel reductions (suppressing degree-2
// non-articulation vertices and merging parallel edges) build a reduction tree.
// A bottom-up DP over blocks weights each vertex by f[u] = number of vertices
// in its already-processed subtree that are series-parallel-reachable from u;
// pairs are counted during reduction-tree traversal.
// Old code brute-forced all pairs and re-ran reduction for every pair:
// O(n^2 (n+m)) -> TLE on large tests. This is the linear-ish block DP.
// Tarjan and reduction-tree DFS are implemented iteratively (old AC-style
// recursive code overflows the stack on a 1e5-vertex chain on macOS).
struct Solver {
    int n,m;
    vector<vector<int>> g;
    vector<vector<pair<int,int>>> adj;
    vector<int> eu,ev;
    vector<ll> f;
    // reduction structures (reset per block)
    vector<int> px,py,typ,head,tail,to,nxt;
    vector<map<int,int>> mp;
    int cnt,tot;
    // tarjan
    vector<int> dfn,low,par,parEdge,it,estack,vstk;
    int timer;
    vector<char> can;
    vector<int> vis;
    vector<int> buc;
    int rt=0,tim=0;
    ll res;
    vector<int> qv;
    vector<int> mark; int markTok;
    explicit Solver(int n_):n(n_){
        g.assign(n+1,{}); adj.assign(n+1,{});
        f.assign(n+1,1);
        int MAXN=400000+20;
        px.assign(MAXN,0); py.assign(MAXN,0); typ.assign(MAXN,0);
        head.assign(MAXN,0); tail.assign(MAXN,0);
        to.assign(MAXN*2,0); nxt.assign(MAXN*2,0);
        mp.resize(n+1);
        dfn.assign(n+1,0); low.assign(n+1,0); par.assign(n+1,0); parEdge.assign(n+1,-1);
        it.assign(n+1,0); estack.reserve(200000); vstk.reserve(200000);
        can.assign(n+1,0); vis.assign(n+1,0);
        buc.reserve(200000);
        mark.assign(n+1,0); markTok=0;
        timer=0; res=0; tim=0;
    }
    void addEdge(int u,int v,int id){
        eu[id]=u; ev[id]=v;
        g[u].push_back(v); g[v].push_back(u);
        adj[u].push_back({v,id}); adj[v].push_back({u,id});
    }
    inline void ins(int i,int j,int k){
        if(typ[i]==typ[k]){ head[k]=head[i]; tail[k]=tail[i]; }
        else { to[++tot]=i; nxt[tot]=0; head[k]=tail[k]=tot; }
        if(typ[j]==typ[k]){ nxt[tail[k]]=head[j]; tail[k]=tail[j]; }
        else { to[++tot]=j; nxt[tot]=0; nxt[tail[k]]=tot; tail[k]=tot; }
    }
    inline void cut(int i){
        int x=px[i],y=py[i];
        mp[x].erase(y); mp[y].erase(x);
    }
    void para(int i,int j){
        int k=++cnt;
        typ[k]=1; px[k]=px[i]; py[k]=py[i];
        head[k]=tail[k]=0;
        ins(i,j,k);
        cut(i);
        int x=px[k],y=py[k];
        auto itx=mp[x].find(y);
        if(itx!=mp[x].end()) para(k,itx->second);
        else { mp[x][y]=k; mp[y][x]=k; }
        if(mp[x].size()<=2) qv.push_back(x);
        if(mp[y].size()<=2) qv.push_back(y);
    }
    void series(int i,int j){
        int t=(px[i]==px[j]||px[i]==py[j])?px[i]:py[i];
        int k=++cnt;
        typ[k]=2;
        px[k]=px[i]^py[i]^t;
        py[k]=px[j]^py[j]^t;
        head[k]=tail[k]=0;
        ins(i,j,k);
        cut(i); cut(j);
        int x=px[k],y=py[k];
        auto itx=mp[x].find(y);
        if(itx!=mp[x].end()) para(k,itx->second);
        else { mp[x][y]=k; mp[y][x]=k; }
    }
    void processBlock(vector<int> &o){
        rt=o[0];
        if(o.size()<=2){
            int v=o[1];
            res += f[rt]*f[v];
            f[rt] += f[v];
            return;
        }
        ++tim;
        for(int u:o){ mp[u].clear(); vis[u]=tim; can[u]=0; }
        cnt=0; tot=0;
        // build multigraph of the block from original adjacency
        for(int u:o){
            if(u==rt) continue;
            for(int v:g[u]){
                if(vis[v]==tim && (u<v || v==rt)){
                    int k=++cnt;
                    typ[k]=0; px[k]=u; py[k]=v; head[k]=tail[k]=0;
                    auto itx=mp[u].find(v);
                    if(itx!=mp[u].end()) para(k,itx->second);
                    else { mp[u][v]=k; mp[v][u]=k; }
                }
            }
        }
        qv.clear();
        for(int u:o) if(mp[u].size()<=2) qv.push_back(u);
        int ert=0;
        for(size_t qi=0; qi<qv.size(); qi++){
            int u=qv[qi];
            size_t sz=mp[u].size();
            if(sz==2){
                auto it=mp[u].begin();
                int e1=it->second; ++it; int e2=it->second;
                series(e1,e2);
            }else if(sz==1){
                ert=mp[u].begin()->second;
                break;
            }
        }
        if(!ert){
            for(int u:o) can[u]=0;
            return;
        }
        // gather reachable reduction tree nodes from ert, preorder then reverse
        static vector<int> order;
        order.clear();
        order.push_back(ert);
        for(size_t qi=0; qi<order.size(); qi++){
            int u=order[qi];
            for(int e=head[u]; e; e=nxt[e]) order.push_back(to[e]);
        }
        vector<char> hav(cnt+1,0);
        // process in reverse preorder (children before parent)
        for(int ii=(int)order.size()-1; ii>=0; ii--){
            int u=order[ii];
            bool hv=(px[u]==rt||py[u]==rt);
            for(int e=head[u]; e; e=nxt[e]){
                int v=to[e];
                if(px[v]==rt || py[v]==rt) hv=true;
            }
            hav[u]=hv?1:0;
            if(hv){
                can[px[u]]=1; can[py[u]]=1;
                for(int e=head[u]; e; e=nxt[e]){
                    int v=to[e];
                    can[px[v]]=1; can[py[v]]=1;
                }
            }
            if(typ[u]==1){
                int cc=0;
                for(int e=head[u]; e; e=nxt[e]) if(typ[to[e]]==2) cc++;
                if(u<cnt) cc++;
                res -= (ll)(cc-1)*f[px[u]]*f[py[u]];
            }else if(typ[u]==2){
                buc.clear();
                auto add=[&](int x){ if(vis[x]!=-1){ vis[x]=-1; buc.push_back(x); } };
                add(px[u]); add(py[u]);
                for(int e=head[u]; e; e=nxt[e]){ int v=to[e]; add(px[v]); add(py[v]); }
                ll sum=0;
                for(int t: buc){ vis[t]=tim; res += f[t]*sum; sum += f[t]; }
            }
        }
        for(int u:o){
            if(can[u] && u!=rt){ f[rt]+=f[u]; can[u]=0; }
        }
        can[rt]=0;
    }
    ll run(){
        vector<int> dfsStk;
        dfsStk.reserve(200000);
        for(int s=1;s<=n;s++){
            if(dfn[s]) continue;
            dfn[s]=low[s]=++timer;
            par[s]=0; it[s]=0;
            dfsStk.push_back(s);
            vstk.push_back(s);
            while(!dfsStk.empty()){
                int u=dfsStk.back();
                if(it[u]<(int)g[u].size()){
                    int v=g[u][it[u]++];
                    if(v==par[u]) continue;
                    if(!dfn[v]){
                        par[v]=u; dfn[v]=low[v]=++timer; it[v]=0;
                        dfsStk.push_back(v);
                        vstk.push_back(v);
                    }else{
                        if(dfn[v]<low[u]) low[u]=dfn[v];
                    }
                }else{
                    dfsStk.pop_back();
                    if(!dfsStk.empty()){
                        int p=dfsStk.back();
                        if(low[u]<low[p]) low[p]=low[u];
                        if(low[u]>=dfn[p]){
                            vector<int> o;
                            o.reserve(16);
                            o.push_back(p);
                            while(vstk.back()!=u){
                                o.push_back(vstk.back());
                                vstk.pop_back();
                            }
                            o.push_back(vstk.back());
                            vstk.pop_back();
                            processBlock(o);
                        }
                    }
                }
            }
        }
        return res;
    }
};
int main(){
    int n,m;
    if(scanf("%d %d",&n,&m)!=2) return 0;
    Solver S(n);
    S.eu.assign(m+1,0); S.ev.assign(m+1,0);
    for(int i=1;i<=m;i++){
        int u,v; scanf("%d %d",&u,&v);
        S.addEdge(u,v,i);
    }
    printf("%lld\n",S.run());
    return 0;
}
