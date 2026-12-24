#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    int ans = 0;
    for (int i = 0; i < N; ++i) {
        int h; cin >> h;
        if (M >= h) { M -= h; ++ans; }
        else M = 0;
    }
    cout << ans << "\n";
    return 0;
}
