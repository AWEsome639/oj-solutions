#include <bits/stdc++.h>
using namespace std;
int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    while(t--){
        int n; scanf("%d",&n);
        vector<vector<int>> g(n), rg(n);
        for(int i=0;i<n;i++){
            int m; scanf("%d",&m);
            for(int j=0;j<m;j++){
                int v; scanf("%d",&v); v--;
                g[v].push_back(i); rg[i].push_back(v);
            }
        }
        vector<char> vis(n,0);
        vector<int> order; order.reserve(n);
        for(int s=0;s<n;s++){
            if(vis[s]) continue;
            stack<pair<int,int>> st;
            st.push({s,0}); vis[s]=1;
            while(!st.empty()){
                int u=st.top().first; int &idx=st.top().second;
                if(idx<(int)g[u].size()){
                    int v=g[u][idx++];
                    if(!vis[v]){ vis[v]=1; st.push({v,0}); }
                } else {
                    order.push_back(u); st.pop();
                }
            }
        }
        vector<int> comp(n,-1), csize;
        int cc=0;
        for(int i=n-1;i>=0;i--){
            int s=order[i];
            if(comp[s]!=-1) continue;
            int sz=0;
            stack<int> st; st.push(s); comp[s]=cc;
            while(!st.empty()){
                int u=st.top(); st.pop(); sz++;
                for(int v: rg[u]) if(comp[v]==-1){ comp[v]=cc; st.push(v); }
            }
            csize.push_back(sz);
            cc++;
        }
        vector<char> hasIn(cc,0);
        for(int u=0;u<n;u++) for(int v: g[u]) if(comp[u]!=comp[v]) hasIn[comp[v]]=1;
        int sources=0, ans=0;
        for(int c=0;c<cc;c++) if(!hasIn[c]){ sources++; ans=csize[c]; }
        if(sources!=1) ans=0;
        printf("%d\n", ans);
    }
    return 0;
}
