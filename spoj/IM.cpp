#include <bits/stdc++.h>
using namespace std;
struct Edge { int to, rev, cap; };
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; if(!(cin>>T)) return 0;
    while(T--){
        int n,m; if(!(cin>>n>>m)) break;
        vector<pair<int,int>> edges;
        edges.reserve(max(0,m));
        for(int i=0;i<m;i++){
            long long u,v; if(!(cin>>u>>v)) break;
            if(u<1||u>n||v<1||v>n) continue;
            edges.push_back({(int)u-1,(int)v-1});
        }
        if(n<3){ cout<<"NO\n"; continue; }
        int V=2*n+1, S=2*1+1, sink=2*n;
        vector<vector<Edge>> g(V);
        auto addEdge=[&](int u,int v,int cap){ Edge a{v,(int)g[v].size(),cap}; Edge b{u,(int)g[u].size(),0}; g[u].push_back(a); g[v].push_back(b); };
        const int INF=1000000;
        for(int v=0;v<n;v++) if(v!=1) addEdge(2*v,2*v+1,1);
        addEdge(2*0+1,sink,1);
        addEdge(2*2+1,sink,1);
        for(auto& e:edges){
            int u=e.first, v=e.second;
            auto addArc=[&](int x,int y){
                if(x==0||x==2) return;
                if(y==1) return;
                addEdge(2*x+1,2*y,INF);
            };
            addArc(u,v); addArc(v,u);
        }
        int flow=0;
        vector<int> pv(V), pe(V);
        while(flow<2){
            fill(pv.begin(),pv.end(),-1);
            queue<int> q; q.push(S); pv[S]=S;
            while(!q.empty() && pv[sink]==-1){
                int u=q.front(); q.pop();
                for(int i=0;i<(int)g[u].size();i++){
                    Edge &e=g[u][i];
                    if(e.cap>0 && pv[e.to]==-1){ pv[e.to]=u; pe[e.to]=i; q.push(e.to); if(e.to==sink) break; }
                }
            }
            if(pv[sink]==-1) break;
            int aug=INF;
            for(int v=sink; v!=S; v=pv[v]) aug=min(aug, g[pv[v]][pe[v]].cap);
            for(int v=sink; v!=S; v=pv[v]){ Edge &e=g[pv[v]][pe[v]]; e.cap-=aug; g[v][e.rev].cap+=aug; }
            flow+=aug;
        }
        cout<<(flow>=2?"YES":"NO")<<"\n";
    }
    return 0;
}
