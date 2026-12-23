#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    while (T--) {
        int n, m;

        cin >> n;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];

        cin >> m;
        vector<int> b(m);
        for (int i = 0; i < m; ++i) cin >> b[i];

        sort(a.begin(), a.end());
        sort(b.begin(), b.end());

        int i = 0, j = 0;
        int best = INT_MAX;

        // Merge-style scan: advance the side holding the smaller height.
        while (i < n && j < m) {
            int d = a[i] - b[j];
            if (d < 0) d = -d;
            if (d < best) best = d;
            if (best == 0) break;

            if (a[i] < b[j]) ++i;
            else ++j;
        }

        cout << best << "\n";
    }

    return 0;
}
