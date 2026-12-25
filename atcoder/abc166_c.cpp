#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;
    vector<int> H(N);
    for (int i = 0; i < N; ++i) {
        cin >> H[i];
    }

    // Adjacency list for each observatory
    vector<vector<int>> adj(N);
    for (int i = 0; i < M; ++i) {
        int A, B;
        cin >> A >> B;
        --A; --B; // Convert to 0-based index
        adj[A].push_back(B);
        adj[B].push_back(A);
    }

    int good_count = 0;
    for (int i = 0; i < N; ++i) {
        bool good = true;
        for (int nb : adj[i]) {
            if (H[i] <= H[nb]) {
                good = false;
                break;
            }
        }
        if (good) ++good_count;
    }

    cout << good_count << '\n';
    return 0;
}
