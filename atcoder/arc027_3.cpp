#include <bits/stdc++.h>
using namespace std;
int main(){
    int X,Y; if(!(cin>>X>>Y)) return 0;
    int N; cin>>N;
    vector<int> t(N),h(N);
    for(int i=0;i<N;i++) cin>>t[i]>>h[i];
    int cap=X+Y;
    vector<vector<long long>> dp(X+1, vector<long long>(cap+1, -1));
    dp[0][0]=0;
    for(int i=0;i<N;i++){
        for(int k=X;k>=0;k--) for(int s=cap-t[i];s>=0;s--){
            if(dp[k][s]<0) continue;
            if(k+1<=X && s+t[i]<=cap){
                long long v=dp[k][s]+h[i];
                if(v>dp[k+1][s+t[i]]) dp[k+1][s+t[i]]=v;
            }
        }
    }
    long long ans=0;
    for(int k=0;k<=X;k++) for(int s=0;s<=cap;s++) ans=max(ans,dp[k][s]);
    cout<<ans<<endl;
    return 0;
}
