#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 998244353;
int main(){
    int N; ll K; if (scanf("%d %lld", &N, &K) != 2) return 0;
    vector<ll> A(N + 1);
    for (int i = 1; i <= N; i++) scanf("%lld", &A[i]);
    unordered_map<ll, ll> acc; acc.reserve(1 << 18);
    acc[0] = 1;
    ll S = 1;              // sum of dp[0..i-1]
    ll P = 0;              // prefix sum P_i
    ll dp = 1;
    for (int i = 1; i <= N; i++){
        P += A[i];
        ll bad = 0;
        unordered_map<ll, ll>::iterator it = acc.find(P - K);
        if (it != acc.end()) bad = it->second;
        dp = ((S - bad) % MOD + MOD) % MOD;
        S = (S + dp) % MOD;
        acc[P] = (acc[P] + dp) % MOD;
    }
    printf("%lld\n", dp);
    return 0;
}
