#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N, W; cin >> N >> W;
    vector<long long> dp(W+1, 0);
    for (int i=0;i<N;i++){
        long long w, v; cin >> w >> v;
        for (int j=W;j>=(int)w;j--){
            long long cand = dp[j-(int)w] + v;
            if (cand > dp[j]) dp[j] = cand;
        }
    }
    cout << dp[W] << "\n";
    return 0;
}
