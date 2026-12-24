#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    if (!(cin >> N >> Q)) return 0;
    vector<char> has(N, 1);
    for (int i = 0; i < Q; ++i) { int t; cin >> t; has[t - 1] ^= 1; }
    int ans = 0;
    for (int i = 0; i < N; ++i) ans += has[i];
    cout << ans << "\n";
    return 0;
}
