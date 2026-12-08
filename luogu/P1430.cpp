#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
int main(){
    int T; if(scanf("%d",&T)!=1)return 0;
    while(T--){
        int n; if(scanf("%d",&n)!=1) return 0;
        vector<ll> a(n+1), pre(n+1,0);
        for(int i=1;i<=n;i++){ if(scanf("%lld",&a[i])!=1) return 0; pre[i]=pre[i-1]+a[i]; }
        // dp[i][j]：区间 [i,j] 轮到你取，你能拿到的最大总分
        vector<vector<ll>> dp(n+2, vector<ll>(n+2,0));
        vector<vector<ll>> cmin(n+3, vector<ll>(n+2,0));  // min(0, dp[t][j], t>=i)
        vector<vector<ll>> rmin(n+2, vector<ll>(n+2,0));  // min(0, dp[i][t], t<=j)
        for(int len=1;len<=n;len++){
            for(int i=1;i+len-1<=n;i++){
                int j=i+len-1;
                ll sum=pre[j]-pre[i-1];
                ll m1=cmin[i+1][j];     // 取左端后剩 [k+1,j]
                ll m2=rmin[i][j-1];     // 取右端后剩 [i,k-1]
                dp[i][j]=sum-min(m1,m2);
                cmin[i][j]=min(dp[i][j], m1);
                rmin[i][j]=min(dp[i][j], m2);
            }
        }
        printf("%lld\n", dp[1][n]);
    }
    return 0;
}
