#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int a,b,m; cin>>a>>b>>m;
    vector<int> A(m), B(m), ord(m);
    for(int i=0;i<m;i++){ cin>>A[i]>>B[i]; ord[i]=i; }
    sort(ord.begin(),ord.end(),[&](int x,int y){
        if(A[x]!=A[y]) return A[x]<A[y];
        return B[x]>B[y];
    });
    vector<int> dir(m);
    int R=-1;
    for(int i:ord){
        if(B[i]<=R) dir[i]=0;
        else { dir[i]=1; R=B[i]; }
    }
    int n=a+b;
    vector<vector<int>> g(n+1);
    for(int i=1;i<a;i++) g[i].push_back(i+1);
    for(int i=1;i<b;i++) g[a+i].push_back(a+i+1);
    for(int i=0;i<m;i++){
        int u=A[i], v=a+B[i];
        if(dir[i]==0) g[u].push_back(v);
        else g[v].push_back(u);
    }
    vector<int> dfn(n+1,-1), low(n+1), col(n+1), instk(n+1), idx(n+1,0), stk;
    int timer=0, scc=0;
    for(int s=1;s<=n;s++){
        if(dfn[s]!=-1) continue;
        vector<int> st;
        dfn[s]=low[s]=timer++; stk.push_back(s); instk[s]=1; st.push_back(s);
        while(!st.empty()){
            int u=st.back();
            if(idx[u]<(int)g[u].size()){
                int v=g[u][idx[u]++];
                if(dfn[v]==-1){
                    dfn[v]=low[v]=timer++; stk.push_back(v); instk[v]=1; st.push_back(v);
                } else if(instk[v]) low[u]=min(low[u],dfn[v]);
            } else {
                if(low[u]==dfn[u]){
                    scc++;
                    while(true){
                        int x=stk.back(); stk.pop_back(); instk[x]=0; col[x]=scc;
                        if(x==u) break;
                    }
                }
                st.pop_back();
                if(!st.empty()){ int p=st.back(); low[p]=min(low[p],low[u]); }
            }
        }
    }
    cout<<scc<<"\n";
    for(int i=0;i<m;i++) cout<<dir[i]<<(i+1==m?"\n":" ");
    return 0;
}
// Time: O((a+b+m) log m), Memory: O(a+b+m)
