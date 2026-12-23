#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Read n and m
    int n, m;
    cin >> n >> m;

    // Read the array a
    vector<int> a(n);
    unordered_map<int, int> index_map; // Map to store the index of each element
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        index_map[a[i]] = i + 1; // Store 1-based index
    }

    // Process each query
    while (m--) {
        int q;
        cin >> q;
        if (index_map.count(q)) {
            cout << index_map[q] << '\n';
        } else {
            cout << -1 << '\n';
        }
    }

    return 0;
}
