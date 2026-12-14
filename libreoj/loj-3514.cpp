#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin >> n;
    string S,T; cin >> S;
    vector<long long> A(n+1), B(n+1);
    for(int i=1;i<=n;i++) cin >> A[i];
    cin >> T;
    for(int j=1;j<=n;j++) cin >> B[j];
    vector<vector<long long>> dp(n+1, vector<long long>(n+1,0));
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            dp[i][j]=max(dp[i-1][j], dp[i][j-1]);
            bool ok=false;
            if(S[i-1]=='W' && T[j-1]=='L' && A[i]>B[j]) ok=true;
            if(S[i-1]=='L' && T[j-1]=='W' && A[i]<B[j]) ok=true;
            if(ok) dp[i][j]=max(dp[i][j], dp[i-1][j-1]+A[i]+B[j]);
        }
    }
    cout << dp[n][n] << "\n";
    return 0;
}
// Time: O(n^2), Memory: O(n^2)
