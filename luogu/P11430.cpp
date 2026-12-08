#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
int main(){
    int n,m;
    if(scanf("%d %d",&n,&m)!=2)return 0;
    vector<int> p(n),t(n); vector<ll> o(n);
    for(int i=0;i<n;i++){ if(scanf("%d %d %lld",&p[i],&t[i],&o[i])!=3) return 0; }
    const ll NEG=-(ll)4e18;
    vector<ll> dp(m+1, NEG);
    dp[0]=0;
    for(int i=0;i<n;i++){
        // 先只做一次「学」的转移：把 dp 整体平移 p_i，得到「已学会但还没玩」的状态
        vector<ll> nd(m+1, NEG);
        for(int j=p[i]; j<=m; j++) if(dp[j-p[i]]>NEG/2) nd[j]=dp[j-p[i]];
        // 再在 nd 上做与「学」无关的完全背包（无限次玩）
        for(int j=p[i]+t[i]; j<=m; j++) if(nd[j-t[i]]>NEG/2) nd[j]=max(nd[j], nd[j-t[i]]+o[i]);
        // 与「不玩这个游戏」取较优
        for(int j=0;j<=m;j++){
            if(dp[j]>NEG/2) nd[j]=max(nd[j], dp[j]);
            dp[j]=nd[j];
        }
    }
    ll ans=0;
    for(int j=0;j<=m;j++) if(dp[j]>NEG/2) ans=max(ans,dp[j]);
    printf("%lld\n",ans);
    return 0;
}
