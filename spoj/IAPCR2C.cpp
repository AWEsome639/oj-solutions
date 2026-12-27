#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    for (int kase = 1; kase <= T; ++kase) {
        int n, m;
        cin >> n >> m;
        vector<int> b(m);
        for (int i = 0; i < m; ++i) {
            cin >> b[i];
        }
        sort(b.begin(), b.end());
        int ans = 0;
        int last = 0; // last covered position
        for (int i = 0; i < m; ++i) {
            int l = max(1, b[i] - 1);
            int r = min(n, b[i] + 1);
            if (l > last) {
                ans += r - l + 1;
                last = r;
            } else if (r > last) {
                ans += r - last;
                last = r;
            }
            // else: already covered
        }
        cout << "Case " << kase << ": " << ans << '\n';
    }
    return 0;
}
