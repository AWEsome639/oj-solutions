#include <bits/stdc++.h>
using namespace std;
const int MAXN=2005;
const int P=1000000007;
const int INV2=(P+1)/2;
char s[MAXN][MAXN];
int n,dp[MAXN][MAXN][2];
int main(){
    scanf("%d",&n);
    int cnt=0;
    for(int i=1;i<=n;i++){
        scanf("%s",s[i]+1);
        for(int j=1;j<=n;j++) cnt+=s[i][j]=='.';
    }
    dp[1][0][0]=1;
    dp[0][1][1]=1;
    for(int i=0;i<=n;i++){
        for(int j=0;j<=n;j++){
            if(dp[i][j][0]){
                int tmp=dp[i][j][0];
                if(i<n) dp[i+1][j][0]=(dp[i+1][j][0]+tmp)%P;
                if(j<n && s[i][j+1]=='.') dp[i][j+1][1]=(dp[i][j+1][1]+1LL*tmp*INV2)%P;
            }
            if(dp[i][j][1]){
                int tmp=dp[i][j][1];
                if(j<n) dp[i][j+1][1]=(dp[i][j+1][1]+tmp)%P;
                if(i<n && s[i+1][j]=='.') dp[i+1][j][0]=(dp[i+1][j][0]+1LL*tmp*INV2)%P;
            }
        }
    }
    long long pw=1;
    for(int i=0;i<cnt;i++) pw=pw*2%P;
    long long ans=pw*((dp[n][n][0]+dp[n][n][1])%P)%P;
    printf("%lld\n",ans);
    return 0;
}
// Time: O(N^2), Memory: O(N^2)
