#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,M; if(scanf("%d %d",&N,&M)!=2) return 0;
    vector<vector<int>> adj(N);
    for(int i=0;i<M;i++){ int u,v; scanf("%d %d",&u,&v); --u;--v; adj[u].push_back(v); adj[v].push_back(u); }
    string out; out.reserve((size_t)(2*N)*10);
    {
        vector<int> vis(N,0), it(N,0), st;
        vis[0]=1; st.push_back(0);
        while(!st.empty()){
            int v=st.back();
            if(it[v] < (int)adj[v].size()){
                int w=adj[v][it[v]++];
                if(!vis[w]){ vis[w]=1; out+=to_string(v+1); out+=' '; out+=to_string(w+1); out+='\n'; st.push_back(w); }
            } else st.pop_back();
        }
    }
    {
        vector<int> vis(N,0); vis[0]=1; vector<int> q; q.push_back(0);
        for(size_t qi=0; qi<q.size(); ++qi){
            int v=q[qi];
            for(int w:adj[v]) if(!vis[w]){ vis[w]=1; out+=to_string(v+1); out+=' '; out+=to_string(w+1); out+='\n'; q.push_back(w); }
        }
    }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
