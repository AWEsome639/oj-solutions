#include <bits/stdc++.h>
using namespace std;

int main(){
    int N, K;
    if(!(cin >> N >> K)) return 0;
    vector<long long> d(N);
    long long base = 0;
    for(int i = 0; i < N; i++){
        long long a, b; cin >> a >> b;
        base += a;
        d[i] = b - a;               // gain if this card ends face-down
    }
    // achievable face patterns == union of at most K disjoint intervals
    // dp[k][i] = best gain using at most k intervals within first i cards
    vector<long long> prev(N + 1, 0), cur(N + 1, 0), e(N + 1, 0);
    for(int k = 1; k <= K; k++){
        e[0] = LLONG_MIN / 4;       // no interval can end at position 0
        cur[0] = 0;
        for(int i = 1; i <= N; i++){
            long long extend = max(e[i - 1], prev[i - 1]);  // continue / start new
            e[i] = extend + d[i - 1];
            cur[i] = max(cur[i - 1], e[i]);
        }
        prev.swap(cur);
    }
    cout << base + prev[N] << "\n";
    return 0;
}
