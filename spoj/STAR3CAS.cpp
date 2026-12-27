#include <bits/stdc++.h>
using namespace std;

// Solve one test case
int solve(int n, const vector<int>& x) {
    // dist[i]: minimal moves to reach step i
    vector<int> dist(n + 1, -1);
    queue<int> q;
    dist[0] = 0;
    q.push(0);
    while (!q.empty()) {
        int i = q.front(); q.pop();
        int d = dist[i];
        // Move to i+1
        if (i + 1 <= n && dist[i + 1] == -1) {
            dist[i + 1] = d + 1;
            q.push(i + 1);
        }
        // Move to i + x[i] (only if i < n)
        if (i < n) {
            int j = i + x[i];
            if (j >= 0 && j <= n && dist[j] == -1) {
                dist[j] = d + 1;
                q.push(j);
            }
        }
    }
    return dist[n];
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> x(n);
        for (int i = 0; i < n; ++i) cin >> x[i];
        cout << solve(n, x) << '\n';
    }
    return 0;
}
