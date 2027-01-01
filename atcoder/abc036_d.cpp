#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<vector<int>> g(N+1);
    for(int i=0;i<N-1;i++){ int a,b; scanf("%d %d",&a,&b); g[a].push_back(b); g[b].push_back(a); }
    const long long MOD=1000000007;
    vector<long long> d0(N+1), d1(N+1);
    vector<int> par(N+1,0), order; order.reserve(N);
    vector<int> st; st.push_back(1); par[1]=-1;
    while(!st.empty()){ int v=st.back(); st.pop_back(); order.push_back(v);
        for(int u:g[v]) if(u!=par[v]){ par[u]=v; st.push_back(u); } }
    for(int idx=(int)order.size()-1; idx>=0; idx--){
        int v=order[idx];
        long long w=1,b=1;
        for(int u:g[v]) if(u!=par[v]){ w = w * ((d0[u]+d1[u])%MOD) % MOD; b = b * d0[u] % MOD; }
        d0[v]=w; d1[v]=b;
    }
    printf("%lld\n", (d0[1]+d1[1])%MOD);
    return 0;
}
