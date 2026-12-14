#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n,m; cin>>n>>m;
    int N=2*m;
    vector<vector<int>> g(N), rg(N);
    auto addEdge=[&](int u,int v){ g[u].push_back(v); rg[v].push_back(u); };
    for(int i=0;i<n;i++){
        int a,sa,b,sb; cin>>a>>sa>>b>>sb;
        --a; --b;
        int l1 = (sa==1) ? 2*a : 2*a+1;
        int l2 = (sb==1) ? 2*b : 2*b+1;
        addEdge(l1^1, l2);
        addEdge(l2^1, l1);
    }
    vector<int> order; order.reserve(N);
    vector<char> vis(N,0);
    vector<int> idx(N,0);
    for(int s=0;s<N;s++){
        if(vis[s]) continue;
        stack<int> st; st.push(s); vis[s]=1;
        while(!st.empty()){
            int u=st.top();
            if(idx[u]<(int)g[u].size()){
                int v=g[u][idx[u]++];
                if(!vis[v]){ vis[v]=1; st.push(v); }
            } else { order.push_back(u); st.pop(); }
        }
    }
    vector<int> comp(N,-1);
    int c=0;
    for(int oi=N-1;oi>=0;oi--){
        int s=order[oi];
        if(comp[s]!=-1) continue;
        stack<int> st; st.push(s); comp[s]=c;
        while(!st.empty()){
            int u=st.top(); st.pop();
            for(int v:rg[u]) if(comp[v]==-1){ comp[v]=c; st.push(v); }
        }
        c++;
    }
    for(int i=0;i<m;i++) if(comp[2*i]==comp[2*i+1]){ cout<<"IMPOSSIBLE\n"; return 0; }
    for(int i=0;i<m;i++){
        cout<<(comp[2*i]>comp[2*i+1] ? 1 : 0)<<"\n";
    }
    return 0;
}
// Time: O(n+m), Memory: O(n+m)
