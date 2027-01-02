#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007LL;
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    vector<vector<pair<int,ll>>> g(N);
    for(int i=0;i<N-1;i++){
        int u,v; ll w;
        scanf("%d %d %lld",&u,&v,&w);
        --u; --v;
        g[u].push_back({v,w});
        g[v].push_back({u,w});
    }
    vector<ll> d(N,0);
    vector<char> vis(N,0);
    vector<int> st; st.push_back(0); vis[0]=1;
    while(!st.empty()){
        int u=st.back(); st.pop_back();
        for(size_t k=0;k<g[u].size();k++){
            int v=g[u][k].first; ll w=g[u][k].second;
            if(!vis[v]){ vis[v]=1; d[v]=d[u]^w; st.push_back(v); }
        }
    }
    ll ans=0;
    for(int b=0;b<60;b++){
        ll c1=0;
        for(int i=0;i<N;i++) if((d[i]>>b)&1LL) c1++;
        ll c0=(ll)N-c1;
        ll pairs=(c1%MOD)*((c0%MOD))%MOD;
        ll pw=(1LL<<b)%MOD;
        ans=(ans+pairs*pw)%MOD;
    }
    printf("%lld\n",ans);
    return 0;
}
