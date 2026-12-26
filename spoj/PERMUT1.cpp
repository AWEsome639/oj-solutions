#include <bits/stdc++.h>
using namespace std;
int main(){
    int d;
    if(scanf("%d",&d)!=1) return 0;
    while(d--){
        int n,k;
        scanf("%d %d",&n,&k);
        static long long dp[13][100];
        memset(dp,0,sizeof(dp));
        dp[0][0]=1;
        for(int i=1;i<=n;i++){
            for(int j=0;j<=k && j<100;j++){
                long long s=0;
                for(int t=0;t<=i-1 && t<=j;t++) s+=dp[i-1][j-t];
                dp[i][j]=s;
            }
        }
        printf("%lld\n", k<100? dp[n][k] : 0);
    }
    return 0;
}
