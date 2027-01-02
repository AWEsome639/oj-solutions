#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 998244353;

int main(){
    int N, M;
    if(scanf("%d %d", &N, &M)!=2) return 0;
    vector<vector<long long>> C(N + 1, vector<long long>(N + 1, 0));
    for(int i = 0; i <= N; i++){
        C[i][0] = 1;
        for(int j = 1; j <= i; j++) C[i][j] = (C[i-1][j-1] + C[i-1][j]) % MOD;
    }
    vector<long long> dp(M + 1, 0), ndp(M + 1, 0);
    dp[M] = 1;
    for(int bit = 0; bit < 20; bit++){
        fill(ndp.begin(), ndp.end(), 0);
        bool any = false;
        for(int r = 0; r <= M; r++){
            if(!dp[r]) continue;
            any = true;
            if(r % 2 != 0) continue; // odd remainder can never be handled by even bit counts
            int lim = min(N, r);
            for(int c = 0; c <= lim; c += 2){
                int nr = (r - c) / 2;
                ndp[nr] = (ndp[nr] + dp[r] * C[N][c]) % MOD;
            }
        }
        dp.swap(ndp);
        if(!any) break;
    }
    printf("%lld\n", dp[0] % MOD);
    return 0;
}
