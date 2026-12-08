#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    // r[i][j]，1<=i<j<=n，按上三角逐行给出
    vector<vector<ll>> r(n+1, vector<ll>(n+1, 0));
    for(int i=1;i<=n-1;i++){
        for(int j=i+1;j<=n;j++){
            if(scanf("%lld",&r[i][j])!=1) return 0;
        }
    }
    const ll INF=(ll)4e18;
    vector<ll> dp(n+1, INF);
    dp[1]=0;
    for(int i=1;i<=n;i++){
        if(dp[i]>=INF) continue;
        for(int j=i+1;j<=n;j++) dp[j]=min(dp[j], dp[i]+r[i][j]);
    }
    printf("%lld\n", dp[n]);
    return 0;
}
