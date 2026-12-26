#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    // Map from value to vector of indices (1-based)
    unordered_map<int, vector<int>> pos;
    for (int i = 0; i < N; ++i) {
        pos[A[i]].push_back(i + 1);
    }

    for (int q = 0; q < Q; ++q) {
        int x, k;
        cin >> x >> k;
        if (pos.count(x) && (int)pos[x].size() >= k) {
            cout << pos[x][k - 1] << '\n';
        } else {
            cout << -1 << '\n';
        }
    }

    return 0;
}
