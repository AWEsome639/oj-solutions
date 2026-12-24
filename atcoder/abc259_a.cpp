#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N, M, X, T, D;
    if (!(cin >> N >> M >> X >> T >> D)) return 0;
    long long ans = (M >= X) ? T : T - (X - M) * D;
    cout << ans << "\n";
    return 0;
}
