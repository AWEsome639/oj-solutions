#include <bits/stdc++.h>
using namespace std;

// C1TABOVI - Tabovi
// Min operations to transform P to K with allowed range add/del

int main() {
    int N;
    cin >> N;
    vector<int> P(N), K(N), d(N+2, 0);
    for(int i=0; i<N; ++i) cin >> P[i];
    for(int i=0; i<N; ++i) cin >> K[i];
    // Compute d_i = K_i - P_i, with d_0 = 0, d_{N+1} = 0
    for(int i=1; i<=N; ++i) d[i] = K[i-1] - P[i-1];
    int ans = 0;
    for(int i=1; i<=N+1; ++i) {
        ans += abs(d[i] - d[i-1]);
    }
    cout << ans/2 << endl;
    return 0;
}
