#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    if (!(cin >> N >> K)) return 0;
    vector<char> has(K, 0);
    for (int i = 0; i < N; ++i) {
        long long a; cin >> a;
        if (a < K) has[(int)a] = 1;
    }
    int ans = K;
    for (int i = 0; i < K; ++i) if (!has[i]) { ans = i; break; }
    cout << ans << "\n";
    return 0;
}
