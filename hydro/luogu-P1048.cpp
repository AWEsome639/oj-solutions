#include <bits/stdc++.h>
using namespace std;

int main(){
    int T, M;
    if(scanf("%d %d", &T, &M) != 2) return 0;
    // dp[j] = maximum total value achievable with capacity at most j
    vector<int> dp(T + 1, 0);
    for(int i = 0; i < M; ++i){
        int t, v;
        if(scanf("%d %d", &t, &v) != 2) break;
        if(t > T) continue;                 // this herb can never be picked
        for(int j = T; j >= t; --j){        // descending order keeps it 0/1
            if(dp[j - t] + v > dp[j]) dp[j] = dp[j - t] + v;
        }
    }
    printf("%d\n", dp[T]);
    return 0;
}
