#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int N,Q;
vector<int> head, nxt, to, ew;
inline void addEdge(vector<int>&h, vector<int>&n, vector<int>&t, vector<int>&e, int u,int v,int w){
    t.push_back(v); e.push_back(w); n.push_back(h[u]); h[u]=(int)t.size()-1;
}
int main(){
    if(scanf("%d %d",&N,&Q)!=2) return 0;
    vector<int> U(Q),V(Q),W(Q);
    head.assign(N+1,-1);
    for(int i=0;i<Q;i++){
        int t,u,v; scanf("%d %d %d",&t,&u,&v);
        U[i]=u; V[i]=v; W[i]=t;
        to.push_back(v); ew.push_back(t); nxt.push_back(head[u]); head[u]=(int)to.size()-1;
    }
    // Kosaraju iterative
    vector<int> order; order.reserve(N);
    {
        vector<char> vis(N+1,0);
        vector<int> st; vector<int> it(N+1);
        for(int s=1;s<=N;s++){
            if(vis[s]) continue;
            vis[s]=1; st.push_back(s); it[s]=head[s];
            while(!st.empty()){
                int u=st.back();
                if(it[u]!=-1){
                    int e=it[u]; it[u]=nxt[e];
                    int v=to[e];
                    if(!vis[v]){ vis[v]=1; st.push_back(v); it[v]=head[v]; }
                } else { order.push_back(u); st.pop_back(); }
            }
        }
    }
    // reverse graph
    vector<int> rhead(N+1,-1), rnxt, rto;
    rto.reserve(to.size()); rnxt.reserve(to.size());
    vector<int> src(to.size());
    {
        for(int u=1;u<=N;u++) for(int e=head[u];e!=-1;e=nxt[e]) src[e]=u;
    }
    for(int e=0;e<(int)to.size();e++){
        int u=src[e], v=to[e];
        rto.push_back(u); rnxt.push_back(rhead[v]); rhead[v]=(int)rto.size()-1;
    }
    vector<int> comp(N+1,-1);
    int cc=0;
    for(int i=(int)order.size()-1;i>=0;i--){
        int s=order[i];
        if(comp[s]!=-1) continue;
        comp[s]=cc;
        vector<int> st{s};
        while(!st.empty()){
            int u=st.back(); st.pop_back();
            for(int e=rhead[u];e!=-1;e=rnxt[e]){
                int v=rto[e];
                if(comp[v]==-1){ comp[v]=cc; st.push_back(v); }
            }
        }
        cc++;
    }
    // check strict edges inside same comp
    for(int i=0;i<Q;i++) if(W[i]==1 && comp[U[i]]==comp[V[i]]){ puts("No"); return 0; }
    // DAG longest path
    vector<int> dh(cc,-1), dn, dt, dw;
    vector<int> indeg(cc,0);
    for(int i=0;i<Q;i++){
        int a=comp[U[i]], b=comp[V[i]];
        if(a==b) continue;
        dt.push_back(b); dw.push_back(W[i]); dn.push_back(dh[a]); dh[a]=(int)dt.size()-1;
        indeg[b]++;
    }
    vector<int> dp(cc,0);
    queue<int> q; for(int c=0;c<cc;c++) if(indeg[c]==0) q.push(c);
    vector<int> ord2; ord2.reserve(cc);
    while(!q.empty()){ int u=q.front(); q.pop(); ord2.push_back(u);
        for(int e=dh[u];e!=-1;e=dn[e]){ int v=dt[e]; dp[v]=max(dp[v], dp[u]+dw[e]); if(--indeg[v]==0) q.push(v); } }
    printf("Yes\n");
    for(int i=1;i<=N;i++) printf("%d%c", dp[comp[i]]+1, i==N?'\n':' ');
    return 0;
}
