#include <bits/stdc++.h>
using namespace std;

// MSE08D Lucky cities: vertices lying on at least one odd simple cycle.
// Iterative Tarjan for vertex-biconnected components (edge stack).
// Every block that is non-bipartite contributes all its vertices as lucky.

int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int N,M;
        scanf("%d %d",&N,&M);
        vector<vector<pair<int,int>>> adj(N+1);
        vector<int> eu(M), ev(M);
        for(int i=0;i<M;i++){
            int a,b; scanf("%d %d",&a,&b);
            eu[i]=a; ev[i]=b;
            adj[a].push_back({b,i});
            adj[b].push_back({a,i});
        }
        vector<int> dfn(N+1,0), low(N+1,0), par(N+1,0), pe(N+1,-1), it(N+1,0);
        vector<char> lucky(N+1,0);
        vector<int> estack;
        int timer=0;

        auto process_block = [&](int stopEdge){
            vector<int> verts;
            vector<pair<int,int>> bedges;
            while(true){
                int e = estack.back(); estack.pop_back();
                bedges.push_back({eu[e], ev[e]});
                verts.push_back(eu[e]); verts.push_back(ev[e]);
                if(e == stopEdge) break;
            }
            sort(verts.begin(), verts.end());
            verts.erase(unique(verts.begin(), verts.end()), verts.end());
            if(verts.size() <= 1) return;
            int k = verts.size();
            vector<vector<int>> g(k);
            for(auto &pr : bedges){
                int a = int(lower_bound(verts.begin(), verts.end(), pr.first) - verts.begin());
                int b = int(lower_bound(verts.begin(), verts.end(), pr.second) - verts.begin());
                g[a].push_back(b); g[b].push_back(a);
            }
            vector<int> col(k, -1);
            bool bip = true;
            queue<int> q;
            for(int i=0; i<k && bip; i++){
                if(col[i] != -1) continue;
                col[i] = 0; q.push(i);
                while(!q.empty() && bip){
                    int u = q.front(); q.pop();
                    for(int v : g[u]){
                        if(col[v] == -1){ col[v] = col[u]^1; q.push(v); }
                        else if(col[v] == col[u]){ bip = false; break; }
                    }
                }
            }
            if(!bip){ for(int v : verts) lucky[v] = 1; }
        };

        for(int s=1; s<=N; s++){
            if(dfn[s]) continue;
            dfn[s]=low[s]=++timer; par[s]=0; pe[s]=-1;
            vector<int> st;
            st.push_back(s);
            while(!st.empty()){
                int u = st.back();
                if(it[u] < (int)adj[u].size()){
                    auto pr = adj[u][it[u]++];
                    int v = pr.first, eid = pr.second;
                    if(eid == pe[u]) continue;
                    if(!dfn[v]){
                        estack.push_back(eid);
                        par[v]=u; pe[v]=eid;
                        dfn[v]=low[v]=++timer;
                        st.push_back(v);
                    } else if(dfn[v] < dfn[u]){
                        estack.push_back(eid);
                        low[u] = min(low[u], dfn[v]);
                    }
                } else {
                    st.pop_back();
                    if(par[u] != 0){
                        int p = par[u];
                        low[p] = min(low[p], low[u]);
                        if(low[u] >= dfn[p]) process_block(pe[u]);
                    }
                }
            }
        }
        int ans = 0;
        for(int i=1;i<=N;i++) ans += lucky[i];
        printf("%d\n", ans);
    }
    return 0;
}
