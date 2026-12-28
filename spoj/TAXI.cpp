#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int k; if(!(cin>>k)) return 0;
    while(k--){
        int p,t; long long s,c;
        cin>>p>>t>>s>>c;
        vector<pair<long long,long long>> per(p), taxi(t);
        for(int i=0;i<p;i++) cin>>per[i].first>>per[i].second;
        for(int j=0;j<t;j++) cin>>taxi[j].first>>taxi[j].second;
        long long limit=s*c;
        vector<vector<int>> adj(p);
        for(int i=0;i<p;i++) for(int j=0;j<t;j++){
            long long dx=llabs(per[i].first-taxi[j].first);
            long long dy=llabs(per[i].second-taxi[j].second);
            if(200LL*(dx+dy)<=limit) adj[i].push_back(j);
        }
        // Hopcroft-Karp
        vector<int> matchL(p,-1), matchR(t,-1), dist(p);
        auto bfs=[&](){
            queue<int> q; bool found=false;
            for(int i=0;i<p;i++){
                if(matchL[i]==-1){dist[i]=0; q.push(i);} else dist[i]=-1;
            }
            while(!q.empty()){
                int u=q.front(); q.pop();
                for(int v:adj[u]){
                    int u2=matchR[v];
                    if(u2==-1) found=true;
                    else if(dist[u2]==-1){dist[u2]=dist[u]+1; q.push(u2);}
                }
            }
            return found;
        };
        function<bool(int)> dfs=[&](int u)->bool{
            for(int v:adj[u]){
                int u2=matchR[v];
                if(u2==-1 || (dist[u2]==dist[u]+1 && dfs(u2))){
                    matchL[u]=v; matchR[v]=u; return true;
                }
            }
            dist[u]=-1; return false;
        };
        int res=0;
        while(bfs()){
            for(int i=0;i<p;i++) if(matchL[i]==-1 && dfs(i)) res++;
        }
        cout<<res<<"\n";
    }
    return 0;
}
