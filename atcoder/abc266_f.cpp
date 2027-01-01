#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<vector<int>> adj(N);
    vector<int> deg(N,0);
    for(int i=0;i<N;i++){ int u,v; scanf("%d %d",&u,&v); --u;--v; adj[u].push_back(v); adj[v].push_back(u); deg[u]++; deg[v]++; }
    vector<char> onCycle(N,1);
    vector<int> q;
    for(int i=0;i<N;i++) if(deg[i]==1) q.push_back(i);
    vector<char> removed(N,0);
    for(size_t h=0;h<q.size();h++){
        int u=q[h]; if(removed[u]) continue; removed[u]=1; onCycle[u]=0;
        for(int v:adj[u]) if(!removed[v]){ if(--deg[v]==1) q.push_back(v); }
    }
    vector<int> comp(N,-1);
    for(int i=0;i<N;i++) if(onCycle[i] && comp[i]==-1){
        // 以 i 为根的树上所有点 comp=i
        comp[i]=i; vector<int> st; st.push_back(i);
        while(!st.empty()){
            int u=st.back(); st.pop_back();
            for(int v:adj[u]) if(comp[v]==-1 && !onCycle[v]){ comp[v]=i; st.push_back(v); }
        }
    }
    int Q; scanf("%d",&Q);
    string out;
    while(Q--){
        int x,y; scanf("%d %d",&x,&y); --x;--y;
        out += (comp[x]==comp[y]) ? "Yes\n" : "No\n";
    }
    fputs(out.c_str(),stdout);
    return 0;
}
