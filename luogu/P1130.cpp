#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
int main(){
    int N,M;
    if(scanf("%d %d",&N,&M)!=2)return 0;
    // 输入：M 行，每行 N 个数（第 i 行 = 小组 i 在各步骤的天数）
    vector<vector<ll>> a(M, vector<ll>(N,0));
    for(int i=0;i<M;i++)for(int j=0;j<N;j++){ if(scanf("%lld",&a[i][j])!=1) return 0; }
    vector<ll> dp(M);
    for(int i=0;i<M;i++) dp[i]=a[i][0];
    for(int t=1;t<N;t++){
        vector<ll> nd(M);
        for(int i=0;i<M;i++){
            ll best=dp[i];                 // 留在原小组
            ll from=dp[(i-1+M)%M];         // 从小组成 i-1 换到 i
            if(from<best) best=from;
            nd[i]=a[i][t]+best;
        }
        dp=nd;
    }
    ll ans=dp[0];
    for(int i=1;i<M;i++) ans=min(ans,dp[i]);
    printf("%lld\n", ans);
    return 0;
}
