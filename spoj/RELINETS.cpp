#include <bits/stdc++.h>
using namespace std;
struct Edge{int a,b,c;};
int main(){
    ios::sync_with_stdio(false);
    int cs=0;
    for(;;){
        int n,m; if(!(cin>>n>>m)) break;
        if(n==0&&m==0) break;
        ++cs;
        vector<Edge> e(m);
        for(int i=0;i<m;i++){cin>>e[i].a>>e[i].b>>e[i].c; --e[i].a; --e[i].b;}
        int best=INT_MAX;
        int SZ=1<<m;
        vector<int> cost(SZ,0);
        int tin[16],low[16],timer; bool hasBridge; int vis;
        vector<vector<int>> adj(n);
        function<void(int,int)> dfs=[&](int u,int pe){
            tin[u]=low[u]=timer++; vis++;
            for(int id:adj[u]){
                if(id==pe) continue;
                int v=e[id].a^e[id].b^u;
                if(tin[v]==-1){
                    dfs(v,id);
                    low[u]=min(low[u],low[v]);
                    if(low[v]>tin[u]) hasBridge=true;
                } else low[u]=min(low[u],tin[v]);
            }
        };
        for(int mask=1;mask<SZ;mask++){
            int lb=mask&-mask;
            int bi=__builtin_ctz(lb);
            cost[mask]=cost[mask^lb]+e[bi].c;
            if(cost[mask]>=best) continue;
            for(int i=0;i<n;i++) adj[i].clear();
            for(int i=0;i<m;i++) if(mask>>i&1){adj[e[i].a].push_back(i); adj[e[i].b].push_back(i);}
            fill(tin,tin+n,-1); timer=0; hasBridge=false; vis=0;
            dfs(0,-1);
            if(vis==n && !hasBridge) best=cost[mask];
        }
        if(best<=10000) cout<<"The minimal cost for test case "<<cs<<" is "<<best<<".\n";
        else cout<<"There is no reliable net possible for test case "<<cs<<".\n";
    }
    return 0;
}
