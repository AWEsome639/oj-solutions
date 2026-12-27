#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int m, n;
    int caseNo = 1;
    while (cin >> m >> n) {
        if (m == 0 && n == 0) break;
        int k;
        cin >> k;
        int target = 0;
        for (int i = 0; i < k; ++i) {
            int r, c;
            cin >> r >> c;
            target |= (1 << (r * n + c));
        }
        int total = m * n;
        int fullMask = (1 << total) - 1;
        vector<vector<int>> neighbors(total);
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                int idx = r * n + c;
                for (int dr = -1; dr <= 1; ++dr) {
                    for (int dc = -1; dc <= 1; ++dc) {
                        if (dr == 0 && dc == 0) continue;
                        int nr = (r + dr + m) % m;
                        int nc = (c + dc + n) % n;
                        neighbors[idx].push_back(nr * n + nc);
                    }
                }
            }
        }
        int ans = 0;
        for (int parent = 0; parent <= fullMask; ++parent) {
            int next = 0;
            for (int idx = 0; idx < total; ++idx) {
                int cnt = 0;
                for (int nb : neighbors[idx]) {
                    if (parent & (1 << nb)) ++cnt;
                }
                bool alive = (parent & (1 << idx)) != 0;
                if (alive && (cnt == 2 || cnt == 3)) {
                    next |= (1 << idx);
                } else if (!alive && cnt == 3) {
                    next |= (1 << idx);
                }
            }
            if (next == target) ++ans;
        }
        cout << "Case " << caseNo++ << ": ";
        if (ans == 0) {
            cout << "Garden of Eden.\n";
        } else {
            cout << ans << " possible ancestors.\n";
        }
    }
    return 0;
}
