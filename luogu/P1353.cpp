#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
int main(){
    int n,m;
    if(scanf("%d %d",&n,&m)!=2)return 0;
    vector<ll> d(n+1,0);
    for(int i=1;i<=n;i++){ if(scanf("%lld",&d[i])!=1) return 0; }
    // dp[i][j]：第 i 分钟结束、疲劳度 j 时的最大距离
    const ll NEG=-(ll)4e18;
    vector<vector<ll>> dp(n+1, vector<ll>(m+1, NEG));
    dp[0][0]=0;
    for(int i=0;i<n;i++){
        for(int j=0;j<=m;j++){
            if(dp[i][j]<=NEG/2) continue;
            // 跑步
            if(j<m && i+1<=n) dp[i+1][j+1]=max(dp[i+1][j+1], dp[i][j]+d[i+1]);
            // 休息：疲劳 0 时单纯闲置一分钟
            if(j==0) dp[i+1][0]=max(dp[i+1][0], dp[i][0]);
            // 疲劳 >0 时必须休息到 0，需 j 分钟
            else if(i+j<=n) dp[i+j][0]=max(dp[i+j][0], dp[i][j]);
        }
    }
    printf("%lld\n", dp[n][0]);
    return 0;
}
