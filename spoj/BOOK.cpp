#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, s, b;
        cin >> n >> s >> b;
        vector<int> pages(b);
        for (int i = 0; i < b; ++i) cin >> pages[i];

        int q = b / n;
        int r = b % n;

        // size of each school
        vector<int> sz(n);
        for (int i = 0; i < n; ++i) {
            sz[i] = (i < r) ? q + 1 : q;
        }

        // if school s has size 0, no booklet distributed
        if (sz[s] == 0) {
            cout << 0 << "\n";
            continue;
        }

        // sorted copy
        vector<int> sorted = pages;
        sort(sorted.begin(), sorted.end());

        // compute start index for school s
        int start = 0;
        for (int i = 0; i < s; ++i) start += sz[i];

        int lo = sorted[start];
        int hi = sorted[start + sz[s] - 1];

        // find earliest position in original list with value in [lo, hi]
        int ans = -1;
        for (int j = 0; j < b; ++j) {
            if (pages[j] >= lo && pages[j] <= hi) {
                ans = pages[j];
                break;
            }
        }
        cout << ans << "\n";
    }
    return 0;
}
