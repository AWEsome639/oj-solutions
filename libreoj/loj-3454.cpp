#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n,m; cin>>n>>m;
    vector<string> g(n);
    for(int i=0;i<n;i++) cin>>g[i];
    vector<vector<int>> hid(n,vector<int>(m,-1)), vid(n,vector<int>(m,-1));
    int H=0,V=0;
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(g[i][j]=='#'){
                if(j==0 || g[i][j-1]!='#') H++;
                hid[i][j]=H-1;
            }
        }
    }
    for(int j=0;j<m;j++){
        for(int i=0;i<n;i++){
            if(g[i][j]=='#'){
                if(i==0 || g[i-1][j]!='#') V++;
                vid[i][j]=V-1;
            }
        }
    }
    vector<vector<int>> adj(H);
    for(int i=0;i<n;i++)
        for(int j=0;j<m;j++)
            if(g[i][j]=='#') adj[hid[i][j]].push_back(vid[i][j]);
    vector<int> match(V,-1), vis(V,0);
    function<bool(int,int)> dfs=[&](int u,int tag){
        for(int v:adj[u]){
            if(vis[v]==tag) continue;
            vis[v]=tag;
            if(match[v]==-1 || dfs(match[v],tag)){
                match[v]=u; return true;
            }
        }
        return false;
    };
    int ans=0;
    for(int i=0;i<H;i++) if(dfs(i,i+1)) ans++;
    cout<<ans<<"\n";
    return 0;
}
// Time: O(H*E), Memory: O(nm)
