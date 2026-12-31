#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int N,M; scanf("%d %d",&N,&M);
        vector<array<ll,3>> e(M);
        for(int i=0;i<M;i++){ ll u,v,c; scanf("%lld %lld %lld",&u,&v,&c); e[i]={(ll)c,(ll)u-1,(ll)v-1}; }
        sort(e.begin(), e.end(), [](const array<ll,3>&x, const array<ll,3>&y){ return x[0]<y[0]; });
        vector<ll> dp(N,0);
        ll ans=0;
        int i=0;
        while(i<M){
            int j=i;
            vector<pair<int,ll>> upd;
            while(j<M && e[j][0]==e[i][0]){
                ll c=e[j][0]; int u=(int)e[j][1], v=(int)e[j][2];
                ll cu = dp[v] + c, cv = dp[u] + c;
                upd.push_back({u,cu}); upd.push_back({v,cv});
                j++;
            }
            for(auto &p: upd) if(p.second>dp[p.first]) dp[p.first]=p.second;
            i=j;
        }
        for(int v=0;v<N;v++) ans=max(ans, dp[v]);
        printf("%lld\n", ans);
    }
    return 0;
}
