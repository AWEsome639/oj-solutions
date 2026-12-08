#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int n,m; if(scanf("%d %d",&n,&m)!=2)return 0;
    vector<vector<int>> a(n+1, vector<int>(m+1,0)), dp(n+1, vector<int>(m+1,0));
    for(int i=1;i<=n;i++)for(int j=1;j<=m;j++){ if(scanf("%d",&a[i][j])!=1) return 0; }
    int best=0;
    for(int i=1;i<=n;i++)for(int j=1;j<=m;j++){
        if(a[i][j]==0){ dp[i][j]=0; continue; }
        dp[i][j]=min({dp[i-1][j], dp[i][j-1], dp[i-1][j-1]})+1;
        best=max(best, dp[i][j]);
    }
    printf("%d\n", best);
    return 0;
}
