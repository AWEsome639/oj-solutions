#include <bits/stdc++.h>
using namespace std;

// This program finds the unique strongest programmer if possible, else outputs -1.

int main() {
    int N, M;
    cin >> N >> M;
    // adj[i][j] == true means i is stronger than j
    vector<vector<bool>> adj(N, vector<bool>(N, false));
    for (int i = 0; i < M; ++i) {
        int a, b;
        cin >> a >> b;
        --a; --b; // 0-based indexing
        adj[a][b] = true;
    }
    // Floyd-Warshall to compute transitive closure
    for (int k = 0; k < N; ++k)
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j)
                if (adj[i][k] && adj[k][j])
                    adj[i][j] = true;
    // Find all candidates who are stronger than everyone else
    vector<int> candidates;
    for (int i = 0; i < N; ++i) {
        bool ok = true;
        for (int j = 0; j < N; ++j) {
            if (i == j) continue;
            if (!adj[i][j]) {
                ok = false;
                break;
            }
        }
        if (ok) candidates.push_back(i + 1); // 1-based output
    }
    if (candidates.size() == 1)
        cout << candidates[0] << endl;
    else
        cout << -1 << endl;
    return 0;
}
