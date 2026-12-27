#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    for (int i = 1; i <= T; ++i) {
        int a, b, k;
        cin >> a >> b >> k;
        bool ok = (k >= 1) && (a == b + k);
        cout << "Case " << i << ": " << (ok ? "YES" : "NO") << "\n";
    }
    return 0;
}
