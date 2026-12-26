#include <bits/stdc++.h>
using namespace std;
static const int MOD=10007;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n; scanf("%d",&n);
        vector<vector<int>> adj(n+1);
        for(int i=0;i<n-1;i++){
            int u,v; scanf("%d %d",&u,&v);
            adj[u].push_back(v); adj[v].push_back(u);
        }
        vector<int> parent(n+1,0), order; order.reserve(n);
        vector<int> st; st.reserve(n); st.push_back(1); parent[1]=-1;
        while(!st.empty()){
            int u=st.back(); st.pop_back();
            order.push_back(u);
            for(int v: adj[u]) if(v!=parent[u]){ parent[v]=u; st.push_back(v); }
        }
        vector<int> dp0(n+1), dp1(n+1), w0(n+1), w1(n+1);
        for(int idx=n-1; idx>=0; idx--){
            int u=order[idx];
            long long a0=0,a1=1; long long b0=1,b1=1;
            for(int v: adj[u]) if(parent[v]==u){
                a0 += dp1[v]; b0 = b0 * w1[v] % MOD;
                if(dp0[v] < dp1[v]){ a1 += dp0[v]; b1 = b1 * w0[v] % MOD; }
                else if(dp1[v] < dp0[v]){ a1 += dp1[v]; b1 = b1 * w1[v] % MOD; }
                else { a1 += dp0[v]; b1 = b1 * ((w0[v]+w1[v])%MOD) % MOD; }
            }
            dp0[u]=(int)a0; w0[u]=(int)b0;
            dp1[u]=(int)a1; w1[u]=(int)b1;
        }
        int root=1, best, ways;
        if(dp0[root]<dp1[root]){ best=dp0[root]; ways=w0[root]; }
        else if(dp1[root]<dp0[root]){ best=dp1[root]; ways=w1[root]; }
        else { best=dp0[root]; ways=(w0[root]+w1[root])%MOD; }
        printf("%d %d\n", best, ways);
    }
    return 0;
}
