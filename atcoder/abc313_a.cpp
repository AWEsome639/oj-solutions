#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> P(N);
    for (int i = 0; i < N; ++i) cin >> P[i];
    int mx = -1000000;
    for (int i = 1; i < N; ++i) mx = max(mx, P[i]);
    int ans = 0;
    if (N >= 2) ans = max(0, mx + 1 - P[0]);
    cout << ans << "\n";
    return 0;
}
