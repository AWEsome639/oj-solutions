#include <bits/stdc++.h>
using namespace std;
int dp[3005][3005];
char holed[3005][3005];
int main(){
    int H,W,N; scanf("%d %d %d",&H,&W,&N);
    for(int i=0;i<N;i++){int a,b;scanf("%d %d",&a,&b);holed[a][b]=1;}
    long long ans=0;
    for(int i=H;i>=1;i--)for(int j=W;j>=1;j--){
        if(holed[i][j]) { dp[i][j]=0; continue; }
        int mn=dp[i+1][j]; if(dp[i][j+1]<mn) mn=dp[i][j+1]; if(dp[i+1][j+1]<mn) mn=dp[i+1][j+1];
        dp[i][j]=mn+1; ans+=dp[i][j];
    }
    printf("%lld\n",ans);
    return 0;
}
