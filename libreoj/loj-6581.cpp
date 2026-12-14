#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n,m; cin >> n >> m;
    vector<vector<int>> adj(n+1);
    vector<pair<int,int>> edges;
    vector<int> deg(n+1,0);
    for(int i=0;i<m;i++){
        int a,b; cin >> a >> b;
        edges.push_back({a,b});
        adj[a].push_back(b); adj[b].push_back(a);
        deg[a]++; deg[b]++;
    }
    vector<char> rem(n+1,0);
    queue<int> q;
    for(int i=1;i<=n;i++) if(deg[i]<=1) q.push(i);
    while(!q.empty()){
        int u=q.front(); q.pop();
        if(rem[u]) continue;
        rem[u]=1;
        for(int v: adj[u]) if(!rem[v]){
            deg[v]--;
            if(deg[v]==1) q.push(v);
        }
    }
    vector<int> comp(n+1,-1);
    vector<vector<int>> comps;
    for(int i=1;i<=n;i++) if(comp[i]==-1){
        int c=comps.size();
        queue<int> bq; bq.push(i); comp[i]=c;
        vector<int> vec;
        while(!bq.empty()){
            int u=bq.front(); bq.pop(); vec.push_back(u);
            for(int v: adj[u]) if(comp[v]==-1){ comp[v]=c; bq.push(v);}
        }
        comps.push_back(vec);
    }
    vector<char> hasCore(comps.size(),0);
    for(int c=0;c<(int)comps.size();c++)
        for(int u: comps[c]) if(!rem[u]) hasCore[c]=1;
    vector<pair<int,int>> ans;
    for(auto &e: edges){
        int a=e.first,b=e.second;
        int c=comp[a];
        if(hasCore[c]){
            if(rem[a]!=rem[b]){
                if(!rem[a]) ans.push_back({a,b});
                else ans.push_back({b,a});
            }
        } else {
            if(adj[a].size()==1) ans.push_back({a,b});
            if(adj[b].size()==1) ans.push_back({b,a});
        }
    }
    sort(ans.begin(),ans.end());
    cout << ans.size() << "\n";
    for(auto &p: ans) cout << p.first << ' ' << p.second << "\n";
    return 0;
}
// Time: O(n+m log m), Memory: O(n+m)
