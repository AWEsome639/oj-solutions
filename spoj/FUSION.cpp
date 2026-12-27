#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int K, N;
        cin >> K >> N;
        int ans = INT_MAX;
        for (int i = 0; i < K; ++i) {
            int x, y, z;
            cin >> x >> y >> z;
            int d = max({x, N - x, y, N - y, z, N - z});
            ans = min(ans, d);
        }
        cout << ans << "\n";
    }
    return 0;
}
