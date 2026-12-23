#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    // Precompute last occurrence for each distinct value
    // Since array is non-decreasing, we can just record the last index of each value
    // Use a map from value to last index
    unordered_map<int, int> last_pos;
    for (int i = 0; i < n; ++i) {
        last_pos[a[i]] = i + 1; // 1-based index
    }

    while (m--) {
        int q;
        cin >> q;
        auto it = last_pos.find(q);
        if (it != last_pos.end()) {
            cout << it->second << '\n';
        } else {
            cout << -1 << '\n';
        }
    }

    return 0;
}
