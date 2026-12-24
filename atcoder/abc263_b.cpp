#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> P(N + 1, 0);
    for (int i = 2; i <= N; ++i) cin >> P[i];
    int ans = 0, cur = N;
    while (cur != 1) { cur = P[cur]; ++ans; }
    cout << ans << "\n";
    return 0;
}
