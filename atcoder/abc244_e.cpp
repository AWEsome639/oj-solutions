#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 998244353;

int main(){
    int N, M, K, S, T, X;
    if(!(cin >> N >> M)) return 0;
    cin >> K >> S >> T >> X;
    --S; --T; --X;
    vector<vector<int>> g(N);
    for(int i = 0; i < M; i++){
        int u, v; cin >> u >> v; --u; --v;
        g[u].push_back(v); g[v].push_back(u);
    }
    // dp[parity][v] = number of walks of current length ending at v with parity of #visits to X
    vector<vector<long long>> dp(2, vector<long long>(N, 0)), nd(2, vector<long long>(N, 0));
    dp[0][S] = 1;
    for(int step = 0; step < K; step++){
        for(int p = 0; p < 2; p++) fill(nd[p].begin(), nd[p].end(), 0);
        for(int u = 0; u < N; u++){
            for(int p = 0; p < 2; p++){
                long long c = dp[p][u];
                if(!c) continue;
                for(int v : g[u]){
                    int q = p ^ (v == X ? 1 : 0);
                    nd[q][v] += c;
                    if(nd[q][v] >= MOD) nd[q][v] -= MOD;
                }
            }
        }
        dp.swap(nd);
    }
    cout << dp[0][T] % MOD << "\n";
    return 0;
}
