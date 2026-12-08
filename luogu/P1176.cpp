#include <cstdio>
#include <vector>
using namespace std;
int main(){
    int n,m; if(scanf("%d%d",&n,&m)!=2) return 0;
    vector<vector<char>> bad(n+2, vector<char>(n+2,0));
    for(int i=0;i<m;i++){int x,y;scanf("%d%d",&x,&y);bad[x][y]=1;}
    vector<vector<int>> dp(n+2, vector<int>(n+2,0));
    if(!bad[1][1]) dp[1][1]=1;
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++){
        if(i==1&&j==1) continue;
        if(bad[i][j]) { dp[i][j]=0; continue; }
        dp[i][j]=(dp[i-1][j]+dp[i][j-1])%100003;
    }
    printf("%d\n",dp[n][n]);
    return 0;
}
