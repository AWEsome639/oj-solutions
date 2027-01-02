#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N;
    if(!(cin>>N)) return 0;
    vector<int> C(N), A(N);
    for(int i=1;i<=N-1;i++) cin>>C[i];
    for(int i=1;i<=N-1;i++) cin>>A[i];
    const int INF = 1e9;
    // dp[G] = min bowls chosen in prefix, max good index = G
    vector<int> dp(N, INF), ndp(N, INF);
    dp[0]=0;
    for(int p=1;p<=N-1;p++){
        fill(ndp.begin(), ndp.end(), INF);
        int lo = p - C[p]; if(lo<0) lo=0;
        for(int G=0;G<p;G++){
            if(dp[G]>=INF) continue;
            if(A[p]==1){
                // must include p; needs a good bowl in [lo,p-1]
                if(G>=lo && dp[G]+1<ndp[p]) ndp[p]=dp[G]+1;
            } else {
                // skip
                if(dp[G]<ndp[G]) ndp[G]=dp[G];
                // add p as good bowl
                if(G>=lo && dp[G]+1<ndp[p]) ndp[p]=dp[G]+1;
            }
        }
        dp.swap(ndp);
    }
    int ans=INF;
    for(int G=0;G<N;G++) ans=min(ans, dp[G]);
    cout<<ans<<"\n";
    return 0;
}
