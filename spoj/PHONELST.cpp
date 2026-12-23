#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        int n;
        cin >> n;
        vector<string> a(n);
        for (int i = 0; i < n; i++) cin >> a[i];

        sort(a.begin(), a.end());

        // After sorting, if some number is a prefix of another one,
        // such a pair must appear as two adjacent strings.
        bool consistent = true;
        for (int i = 0; i + 1 < n; i++) {
            if (a[i + 1].size() >= a[i].size() &&
                a[i + 1].compare(0, a[i].size(), a[i]) == 0) {
                consistent = false;
                break;
            }
        }

        cout << (consistent ? "YES" : "NO") << '\n';
    }
    return 0;
}
