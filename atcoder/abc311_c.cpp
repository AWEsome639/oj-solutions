#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;
    vector<int> A(N + 1); // 1-based indexing
    for (int i = 1; i <= N; ++i) {
        cin >> A[i];
    }

    vector<int> vis(N + 1, 0); // 0: unvisited, 1: visiting, 2: visited
    vector<int> path; // To store the current path
    int cycle_start = -1, cycle_end = -1;

    // Try to find a cycle starting from any unvisited node
    for (int start = 1; start <= N; ++start) {
        if (vis[start]) continue;
        int v = start;
        path.clear();
        // Map to record the position of each node in the path
        unordered_map<int, int> pos;
        while (true) {
            if (vis[v] == 2) break; // Already fully processed
            if (pos.count(v)) {
                // Found a cycle
                cycle_start = pos[v];
                cycle_end = path.size();
                break;
            }
            pos[v] = path.size();
            path.push_back(v);
            vis[v] = 1;
            v = A[v];
        }
        // Mark all nodes in path as fully processed
        for (int x : path) vis[x] = 2;
        if (cycle_start != -1) {
            // Output the cycle
            vector<int> cycle;
            for (int i = cycle_start; i < cycle_end; ++i) {
                cycle.push_back(path[i]);
            }
            cout << cycle.size() << '\n';
            for (int i = 0; i < (int)cycle.size(); ++i) {
                cout << cycle[i] << (i + 1 == (int)cycle.size() ? '\n' : ' ');
            }
            return 0;
        }
    }
    // Should never reach here due to problem guarantee
    return 0;
}
