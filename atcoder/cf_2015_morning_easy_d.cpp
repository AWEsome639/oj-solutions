#include <bits/stdc++.h>
using namespace std;
int main(){
    int n; char s[128];
    scanf("%d %s",&n,s);
    int best=0;
    // dp over split m: LCS(s[0..m-1], s[m..n-1])
    vector<vector<int>> dp(n+1, vector<int>(n+1,0));
    for(int m=1;m<n;m++){
        int L=m, R=n-m;
        for(int i=0;i<=L;i++) dp[i][0]=0;
        for(int j=0;j<=R;j++) dp[0][j]=0;
        for(int i=1;i<=L;i++) for(int j=1;j<=R;j++){
            if(s[i-1]==s[m+j-1]) dp[i][j]=dp[i-1][j-1]+1;
            else dp[i][j]=max(dp[i-1][j],dp[i][j-1]);
        }
        best=max(best,dp[L][R]);
    }
    printf("%d\n",n-2*best);
    return 0;
}
