#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    vector<int> A(n);
    for(int i=0;i<n;i++){ if(scanf("%d",&A[i])!=1) return 0; }
    int m; if(scanf("%d",&m)!=1)return 0;
    vector<int> B(m);
    for(int i=0;i<m;i++){ if(scanf("%d",&B[i])!=1) return 0; }
    const ll INF=(ll)4e18;
    auto nxt=[&](ll L,int want)->ll{   // 大于 L 的最小整数，奇偶性为 want(1=奇,0=偶)
        ll c=L+1;
        bool odd=(c&1);
        if((want==1)!=(odd==true)) c++;   // 需要奇却偶数（或反之）
        return c;
    };
    // dp[i][j] = 分配完 A 前 i 个与 B 前 j 个后，最后使用的最小数字
    vector<ll> dp(m+1, INF), nd(m+1, INF);
    dp[0]=0;
    for(int i=0;i<=n;i++){
        if(i>0){
            // 从上一行转来（已在 nd 中体现），这里对每个 j 处理
        }
        for(int j=0;j<=m;j++){
            ll cur=dp[j];
            if(cur>=INF) continue;
            if(i<n){ ll v=nxt(cur,A[i]); if(v<nd[j]) nd[j]=v; }
            if(j<m){ ll v=nxt(cur,B[j]); if(v<dp[j+1]) dp[j+1]=v; }
        }
        if(i<n){ dp=nd; fill(nd.begin(),nd.end(),INF); }
    }
    printf("%lld\n", dp[m]>=INF? -1 : dp[m]);
    return 0;
}
