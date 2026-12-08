#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int N,M;
    if(scanf("%d %d",&N,&M)!=2)return 0;
    vector<vector<int>> a(N+1, vector<int>(M+1,0)), dp(N+1, vector<int>(M+1,0));
    for(int i=1;i<=N;i++)for(int j=1;j<=M;j++){ if(scanf("%d",&a[i][j])!=1) return 0; }
    int best=0;
    for(int i=1;i<=N;i++)for(int j=1;j<=M;j++){
        if(i>1 && j>1 && a[i][j]!=a[i-1][j] && a[i][j]!=a[i][j-1] && a[i][j]==a[i-1][j-1])
            dp[i][j] = 1 + min({dp[i-1][j-1], dp[i-1][j], dp[i][j-1]});
        else dp[i][j]=1;
        best=max(best, dp[i][j]);
    }
    printf("%d\n", best);
    return 0;
}
