#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int X, Y, N;
    if (!(cin >> X >> Y >> N)) return 0;
    int ans = INT_MAX;
    for (int k = 0; k * 3 <= N; ++k) {
        int rest = N - k * 3;
        ans = min(ans, k * Y + rest * X);
    }
    cout << ans << "\n";
    return 0;
}
