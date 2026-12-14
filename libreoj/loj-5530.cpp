#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin>>n;
    vector<int> col(n+1);
    for(int i=1;i<=n;i++) cin>>col[i];
    vector<vector<int>> g(n+1);
    for(int i=1;i<n;i++){
        int u,v; cin>>u>>v;
        g[u].push_back(v); g[v].push_back(u);
    }
    vector<int> par(n+1,0), order;
    vector<bool> vis(n+1,false);
    stack<int> st; st.push(1); vis[1]=true;
    while(!st.empty()){
        int u=st.top(); st.pop();
        order.push_back(u);
        for(int v:g[u]) if(!vis[v]){ vis[v]=true; par[v]=u; st.push(v); }
    }
    vector<vector<pair<int,int>>> best(n+1);
    int ans=0;
    for(int idx=n-1;idx>=0;idx--){
        int u=order[idx];
        vector<pair<int,int>> cand;
        cand.push_back({0,col[u]});
        for(int v:g[u]) if(v!=par[u]){
            for(auto &pr:best[v]) cand.push_back({pr.first+1, pr.second});
        }
        sort(cand.begin(),cand.end(),[](const pair<int,int>&a,const pair<int,int>&b){
            return a.first>b.first;
        });
        // best pair with different colors
        int c1=-1,c2=-1,d1=0,d2=0;
        for(auto &pr:cand){
            if(c1==-1){ d1=pr.first; c1=pr.second; }
            else if(pr.second!=c1){ d2=pr.first; c2=pr.second; break; }
        }
        if(c2!=-1) ans=max(ans,d1+d2);
        // top 3 distinct colors
        vector<pair<int,int>> bu;
        vector<int> seen;
        for(auto &pr:cand){
            bool found=false;
            for(int c:seen) if(c==pr.second){ found=true; break; }
            if(!found){ seen.push_back(pr.second); bu.push_back(pr); }
            if((int)bu.size()>=3) break;
        }
        best[u]=bu;
    }
    cout<<ans<<"\n";
    return 0;
}
// Time: O(n log n), Memory: O(n)
