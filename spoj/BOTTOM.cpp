#include <bits/stdc++.h>
using namespace std;
int main(){
    int n;
    while(scanf("%d",&n)==1 && n!=0){
        int m; scanf("%d",&m);
        vector<vector<int>> g(n), rg(n);
        vector<pair<int,int>> edges(m);
        for(int i=0;i<m;i++){
            int u,w; scanf("%d %d",&u,&w); u--; w--;
            edges[i]={u,w};
            g[u].push_back(w); rg[w].push_back(u);
        }
        vector<char> vis(n,0);
        vector<int> order; order.reserve(n);
        // iterative DFS for order
        for(int s=0;s<n;s++){
            if(vis[s]) continue;
            vector<pair<int,int>> st;
            st.push_back({s,0}); vis[s]=1;
            while(!st.empty()){
                int u=st.back().first; int &idx=st.back().second;
                if(idx < (int)g[u].size()){
                    int v=g[u][idx++];
                    if(!vis[v]){ vis[v]=1; st.push_back({v,0}); }
                } else {
                    order.push_back(u); st.pop_back();
                }
            }
        }
        vector<int> comp(n,-1);
        int cc=0;
        for(int i=n-1;i>=0;i--){
            int s=order[i];
            if(comp[s]!=-1) continue;
            stack<int> st; st.push(s); comp[s]=cc;
            while(!st.empty()){
                int u=st.top(); st.pop();
                for(int v: rg[u]) if(comp[v]==-1){ comp[v]=cc; st.push(v); }
            }
            cc++;
        }
        vector<char> outEdge(cc,0);
        for(auto &e: edges){ if(comp[e.first]!=comp[e.second]) outEdge[comp[e.first]]=1; }
        bool first=true;
        for(int v=0;v<n;v++){
            if(!outEdge[comp[v]]){
                if(!first) putchar(' ');
                printf("%d", v+1);
                first=false;
            }
        }
        printf("\n");
    }
    return 0;
}
