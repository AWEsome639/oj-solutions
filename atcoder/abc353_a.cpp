#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> H(N);
    for (int i = 0; i < N; ++i) cin >> H[i];
    int ans = -1;
    for (int i = 1; i < N; ++i) { if (H[i] > H[0]) { ans = i + 1; break; } }
    cout << ans << "\n";
    return 0;
}
