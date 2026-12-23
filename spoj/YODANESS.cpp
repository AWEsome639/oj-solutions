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

        vector<string> yoda(n), normal(n);
        for (int i = 0; i < n; i++) cin >> yoda[i];
        for (int i = 0; i < n; i++) cin >> normal[i];

        // Map each word to its position in the correct sentence (1-based).
        unordered_map<string, int> pos;
        pos.reserve((size_t)n * 2 + 10);
        for (int i = 0; i < n; i++) pos[normal[i]] = i + 1;

        // Fenwick tree over positions 1..n.
        vector<int> tree(n + 1, 0);
        long long inversions = 0;

        for (int i = 0; i < n; i++) {
            int p = pos[yoda[i]];

            // Number of already inserted positions that are <= p.
            int notGreater = 0;
            for (int x = p; x > 0; x -= x & (-x)) notGreater += tree[x];

            // Those not less than or equal to p form inversions with p.
            inversions += (long long)i - notGreater;

            for (int x = p; x <= n; x += x & (-x)) tree[x]++;
        }

        cout << inversions << "\n";
    }

    return 0;
}
