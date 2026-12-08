#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
int main(){
    int n,k; if(scanf("%d %d",&n,&k)!=2)return 0;
    vector<ll> a(n);
    for(int i=0;i<n;i++){ if(scanf("%lld",&a[i])!=1) return 0; }
    // dp[i][j][t]：a[i..j] 中恰用 t 个乘号（其余加号），括号任意时的最大值
    vector<vector<vector<ll>>> dp(n, vector<vector<ll>>(n, vector<ll>(k+1, -1)));
    for(int i=0;i<n;i++) dp[i][i][0]=a[i];
    for(int len=2;len<=n;len++){
        for(int i=0;i+len-1<n;i++){
            int j=i+len-1;
            for(int s=i;s<j;s++){
                int leftOps=s-i, rightOps=j-s-1;
                for(int t1=0;t1<=min(k,leftOps);t1++){
                    if(dp[i][s][t1]<0) continue;
                    for(int t2=0;t2<=min(k,rightOps);t2++){
                        if(dp[s+1][j][t2]<0) continue;
                        // 乘号连接
                        if(t1+t2+1<=k) dp[i][j][t1+t2+1]=max(dp[i][j][t1+t2+1], dp[i][s][t1]*dp[s+1][j][t2]);
                        // 加号连接
                        if(t1+t2<=k) dp[i][j][t1+t2]=max(dp[i][j][t1+t2], dp[i][s][t1]+dp[s+1][j][t2]);
                    }
                }
            }
        }
    }
    printf("%lld\n", dp[0][n-1][k]);
    return 0;
}
